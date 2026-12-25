#include <gtest/gtest.h>
#include <stdexcept>
#include "TreeIndex.hpp"
#include "ArraySequence.hpp"


TEST(TreeIndexTest, Empty) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    EXPECT_EQ(idx.GetCount(), 0);
    EXPECT_FALSE(idx.ContainsKey("x"));
    EXPECT_THROW(idx.Get("x"), std::out_of_range);
}

TEST(TreeIndexTest, InsertAndGet) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    ArraySequence<int> v;
    v.PushBack(42);
    idx.Add("Иванов", v);
    EXPECT_EQ(idx.GetCount(), 1);
    EXPECT_TRUE(idx.ContainsKey("Иванов"));
    auto result = idx.Get("Иванов");
    ASSERT_EQ(result.GetCount(), 1);
    EXPECT_EQ(result.Get(0), 42);
}

TEST(TreeIndexTest, MultipleInserts) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    ArraySequence<int> v1; v1.PushBack(1);
    ArraySequence<int> v2; v2.PushBack(2);
    ArraySequence<int> v3; v3.PushBack(3);
    idx.Add("Иванов", v1);
    idx.Add("Петров", v2);
    idx.Add("Сидоров", v3);
    EXPECT_EQ(idx.GetCount(), 3);
    EXPECT_EQ(idx.Get("Иванов").Get(0), 1);
    EXPECT_EQ(idx.Get("Петров").Get(0), 2);
    EXPECT_EQ(idx.Get("Сидоров").Get(0), 3);
}

TEST(TreeIndexTest, Remove) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    ArraySequence<int> v; v.PushBack(42);
    idx.Add("Иванов", v);    
    idx.Remove("Иванов");
    EXPECT_EQ(idx.GetCount(), 0);
    EXPECT_FALSE(idx.ContainsKey("Иванов"));
    EXPECT_THROW(idx.Get("Иванов"), std::out_of_range);
}

TEST(TreeIndexTest, RemoveNonExistent) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    EXPECT_THROW(idx.Remove("nonexistent"), std::out_of_range);
}

TEST(TreeIndexTest, DuplicateKeyAppends) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    ArraySequence<int> v1; v1.PushBack(42);
    ArraySequence<int> v2; v2.PushBack(57);
    ArraySequence<int> v3; v3.PushBack(99);
    idx.Add("1980", v1);
    idx.Add("1980", v2); 
    idx.Add("1980", v3);  
    auto result = idx.Get("1980");
    ASSERT_EQ(result.GetCount(), 3);  
    EXPECT_EQ(result.Get(0), 42);
    EXPECT_EQ(result.Get(1), 57);
    EXPECT_EQ(result.Get(2), 99);
}

TEST(TreeIndexTest, GetRangeSimple) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    ArraySequence<int> v1, v2, v3, v4;
    v1.PushBack(1);
    v2.PushBack(2);
    v3.PushBack(3);
    v4.PushBack(4);
    idx.Add("a", v1);
    idx.Add("b", v2);
    idx.Add("c", v3);
    idx.Add("d", v4);
    int count = 0;
    idx.GetRange("b", "d", [&](const std::string& key, const ArraySequence<int>&) {
        count++;
        EXPECT_TRUE(key == "b" || key == "c" || key == "d");
    });
    EXPECT_EQ(count, 3);
}

TEST(TreeIndexTest, GetRangeSingleElement) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    ArraySequence<int> v;
    v.PushBack(42);
    idx.Add("b", v);
    idx.Add("c", v);
    idx.Add("d", v);
    int count = 0;
    idx.GetRange("b", "b", [&](const std::string& key, const ArraySequence<int>&) {
        count++;
        EXPECT_EQ(key, "b");
    });
    EXPECT_EQ(count, 1);
}

TEST(TreeIndexTest, GetRangeMirror) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    ArraySequence<int> v;
    v.PushBack(42);
    idx.Add("d", v);
    idx.Add("c", v);
    idx.Add("b", v);
    idx.Add("a", v);  
    int count = 0;
    idx.GetRange("a", "d", [&](const std::string&, const ArraySequence<int>&) {
        count++;
    });
    EXPECT_EQ(count, 4);   
}

TEST(TreeIndexTest, GetRangeEmpty) {
    TreeIndex<std::string, ArraySequence<int>> idx;
    ArraySequence<int> v;
    v.PushBack(42);
    idx.Add("a", v);
    idx.Add("b", v);
    int count = 0;
    idx.GetRange("x", "z", [&](const std::string&, const ArraySequence<int>&) {
        count++;
    });
    EXPECT_EQ(count, 0);
}

