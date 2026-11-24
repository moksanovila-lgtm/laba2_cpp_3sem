#include <gtest/gtest.h>
#include <stdexcept>
#include "PersonIndexer.hpp"
#include "Person.hpp"
#include "ArraySequence.hpp"


static ArraySequence<Person> MakeTestData() {
    ArraySequence<Person> data;
    data.Append(Person("Иван", "Иванович", "Иванов", 1980));
    data.Append(Person("Пётр", "Петрович", "Петров", 1975));
    data.Append(Person("Сидор", "Сидорович", "Сидоров", 1980));
    return data;
}

TEST(PersonIndexerTest, BuildAndGet) {
    auto data = MakeTestData();
    ArraySequence<std::string> attrs;
    attrs.Append("fullName");
    attrs.Append("birthYear");
    PersonIndexer indexer;
    indexer.Build(data, attrs, 2019);
    auto* idx = indexer.GetIndex("fullName");
    ASSERT_NE(idx, nullptr);
    EXPECT_EQ(idx->GetCount(), 3);
    auto res0 = idx->Get("Иванов Иван Иванович");
    ASSERT_EQ(res0.GetCount(), 1);
    EXPECT_EQ(res0.Get(0), 0);
    auto res1 = idx->Get("Петров Пётр Петрович");
    ASSERT_EQ(res1.GetCount(), 1);
    EXPECT_EQ(res1.Get(0), 1);
}

TEST(PersonIndexerTest, DuplicateKeyReturnsAll) {
    auto data = MakeTestData(); 
    ArraySequence<std::string> attrs;
    attrs.Append("birthYear");
    PersonIndexer indexer;
    indexer.Build(data, attrs, 2019);
    auto* idx = indexer.GetIndex("birthYear");
    ASSERT_NE(idx, nullptr);
    auto res1980 = idx->Get("1980");
    ASSERT_EQ(res1980.GetCount(), 2);
    EXPECT_EQ(res1980.Get(0), 0);
    EXPECT_EQ(res1980.Get(1), 2);
    auto res1975 = idx->Get("1975");
    ASSERT_EQ(res1975.GetCount(), 1);
    EXPECT_EQ(res1975.Get(0), 1);
}

TEST(PersonIndexerTest, CompositeAttribute) {
    auto data = MakeTestData();
    ArraySequence<std::string> attrs;
    attrs.Append("(lastName,birthYear,firstName)");
    PersonIndexer indexer;
    indexer.Build(data, attrs, 2019);
    auto* idx = indexer.GetIndex("(lastName,birthYear,firstName)");
    ASSERT_NE(idx, nullptr);
    auto res = idx->Get("Иванов#1980#Иван");
    ASSERT_EQ(res.GetCount(), 1);
    EXPECT_EQ(res.Get(0), 0);
}

TEST(PersonIndexerTest, UnknownAttributeThrows) {
    auto data = MakeTestData();
    ArraySequence<std::string> attrs;
    attrs.Append("unknown_attribute");
    PersonIndexer indexer;
    EXPECT_THROW(indexer.Build(data, attrs, 2026), std::invalid_argument);
}

TEST(PersonIndexerTest, GetIndexForUnknownAttributeReturnsNull) {
    auto data = MakeTestData();
    ArraySequence<std::string> attrs;
    attrs.Append("fullName");
    PersonIndexer indexer;
    indexer.Build(data, attrs, 2026);
    EXPECT_EQ(indexer.GetIndex("unknown"), nullptr);
}

TEST(PersonIndexerTest, GetAttributes) {
    auto data = MakeTestData();
    ArraySequence<std::string> attrs;
    attrs.Append("fullName");
    attrs.Append("birthYear");
    PersonIndexer indexer;
    indexer.Build(data, attrs, 2026);
    auto result = indexer.GetAttributes();
    ASSERT_EQ(result.GetCount(), 2);
    EXPECT_EQ(result.Get(0), "fullName");
    EXPECT_EQ(result.Get(1), "birthYear");
}

TEST(PersonIndexerTest, EmptyData) {
    ArraySequence<Person> data;
    ArraySequence<std::string> attrs;
    attrs.Append("fullName");
    PersonIndexer indexer;
    indexer.Build(data, attrs, 2026);
    auto* idx = indexer.GetIndex("fullName");
    ASSERT_NE(idx, nullptr);
    EXPECT_EQ(idx->GetCount(), 0);
}