#include <gtest/gtest.h>
#include <stdexcept>
#include "CsvLoader.hpp"

TEST(CsvLoaderTest, LoadNonExistentFileThrows) {
    EXPECT_THROW(CsvLoader::Load("data/test/nonexistent.csv"), std::runtime_error);
}

TEST(CsvLoaderTest, LoadOnePerson) {
    auto data = CsvLoader::Load("data/test/one.csv");
    ASSERT_EQ(data.GetCount(), 1);
    EXPECT_EQ(data.Get(0).GetLastName(), "Иванов");
    EXPECT_EQ(data.Get(0).GetFirstName(), "Иван");
    EXPECT_EQ(data.Get(0).GetMiddleName(), "Иванович");
    EXPECT_EQ(data.Get(0).GetBirthYear(), 1980);
}

TEST(CsvLoaderTest, LoadEmptyFile) {
    auto data = CsvLoader::Load("data/test/empty.csv");
    EXPECT_EQ(data.GetCount(), 0);
}

TEST(CsvLoaderTest, LoadThreePersons) {
    auto data = CsvLoader::Load("data/test/three.csv");
    ASSERT_EQ(data.GetCount(), 3);
    EXPECT_EQ(data.Get(0).GetLastName(), "Иванов");
    EXPECT_EQ(data.Get(1).GetLastName(), "Петров");
    EXPECT_EQ(data.Get(2).GetLastName(), "Сидоров");
}

TEST(CsvLoaderTest, SaveAndReload) {
    auto data = CsvLoader::Load("data/test/three.csv");
    ASSERT_EQ(data.GetCount(), 3);
    const std::string tmpPath = "data/test/tmp_save_test.csv";
    CsvLoader::Save(tmpPath, data);
    auto reloaded = CsvLoader::Load(tmpPath);
    EXPECT_EQ(reloaded.GetCount(), 3);
    EXPECT_EQ(reloaded.Get(0).GetLastName(), data.Get(0).GetLastName());
    EXPECT_EQ(reloaded.Get(1).GetBirthYear(), data.Get(1).GetBirthYear());
}