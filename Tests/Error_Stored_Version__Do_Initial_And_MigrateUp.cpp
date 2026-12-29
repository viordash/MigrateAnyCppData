#include "../MigrateAnyData/MigrateAnyData.h"
#include "TestsCommon.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(const int argc, const char *argv[]) {
	TestData::V00000002::Snapshot::TTestSettings_curr storedSettings = {};
	storedSettings.Data0 = 110;
	storedSettings.Data1 = 111;

	const uint32_t version = TestData::V00000002::DataMigrate.Version;
	const size_t recordSize = sizeof(storedSettings);
	size_t count = 0;
	if (!MigrateData::CanMigrate(version, 3 * recordSize, &DataMigrateItems, &count) || count != 3) {
		return EXIT_FAILURE;
	}
	if (!MigrateData::CanMigrate(version, recordSize, &DataMigrateItems, nullptr)) {
		return EXIT_FAILURE;
	}
	if (MigrateData::CanMigrate(version, recordSize + 1, &DataMigrateItems, &count) || count != 0) {
		return EXIT_FAILURE;
	}
	if (MigrateData::CanMigrate(version, 0, &DataMigrateItems, &count) ||
		MigrateData::CanMigrate(INITIAL_VERSION, recordSize, &DataMigrateItems, &count) ||
		MigrateData::CanMigrate(0xFFFFFFFF, recordSize, &DataMigrateItems, &count)) {
		return EXIT_FAILURE;
	}

	auto onMigrateDataItem = [](void *parent, void *pItem) -> bool { //
		auto currentSettings = (TestData::V00000003::Snapshot::TTestSettings_curr *)parent;
		memcpy(currentSettings, pItem, TestData::V00000003::DataMigrate.GetSizeOfCurrentData());
		return true;
	};

	TestData::V00000003::Snapshot::TTestSettings_curr settingsV00000003 = {};
	if (MigrateData::Run(0xFFFFFFFF, TestData::V00000003::DataMigrate.Version, &DataMigrateItems, &storedSettings, sizeof(storedSettings), &settingsV00000003,
						 onMigrateDataItem)
		!= MigrateRes_Migrate) {
		return EXIT_FAILURE;
	}
	if (settingsV00000003.Data0 != 0) {
		return EXIT_FAILURE;
	}
	if (settingsV00000003.Data1 != 2) {
		return EXIT_FAILURE;
	}
	if (settingsV00000003.Data2 != 3) {
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
