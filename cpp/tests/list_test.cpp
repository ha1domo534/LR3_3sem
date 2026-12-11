#include "ds/doubly_list.h"
#include "ds/singly_list.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using Strings = std::vector<std::string>;

// Общие проверки для обоих списков (типизированные тесты).
template <typename List>
class ListTest : public ::testing::Test {};

using ListTypes = ::testing::Types<ds::SinglyList, ds::DoublyList>;
TYPED_TEST_SUITE(ListTest, ListTypes);

TYPED_TEST(ListTest, PushFrontAndBack) {
    TypeParam list;
    list.pushBack("b");
    list.pushFront("a");
    list.pushBack("c");
    EXPECT_EQ(list.toVector(), (Strings{"a", "b", "c"}));
    EXPECT_EQ(list.front(), "a");
    EXPECT_EQ(list.back(), "c");
    EXPECT_EQ(list.size(), 3U);
}

TYPED_TEST(ListTest, PushFrontIntoEmptyListSetsTail) {
    TypeParam list;
    list.pushFront("only");
    EXPECT_EQ(list.front(), "only");
    EXPECT_EQ(list.back(), "only");
    list.pushBack("last");
    EXPECT_EQ(list.toVector(), (Strings{"only", "last"}));
}

TYPED_TEST(ListTest, InsertAfterAndBefore) {
    TypeParam list;
    list.pushBack("a");
    list.pushBack("c");
    EXPECT_TRUE(list.insertAfter("a", "b"));
    EXPECT_TRUE(list.insertAfter("c", "d"));       // после хвоста
    EXPECT_TRUE(list.insertBefore("a", "start"));  // перед головой
    EXPECT_TRUE(list.insertBefore("d", "c2"));
    EXPECT_FALSE(list.insertAfter("zzz", "x"));
    EXPECT_FALSE(list.insertBefore("zzz", "x"));
    EXPECT_EQ(list.toVector(), (Strings{"start", "a", "b", "c", "c2", "d"}));
    EXPECT_EQ(list.back(), "d");
}

TYPED_TEST(ListTest, PopFromBothEnds) {
    TypeParam list;
    for (const char* s : {"1", "2", "3"}) list.pushBack(s);
    EXPECT_EQ(list.popFront(), "1");
    EXPECT_EQ(list.popBack(), "3");
    EXPECT_EQ(list.popBack(), "2");
    EXPECT_TRUE(list.empty());
    EXPECT_THROW(list.popFront(), std::underflow_error);
    EXPECT_THROW(list.popBack(), std::underflow_error);
    EXPECT_THROW(static_cast<void>(list.front()), std::underflow_error);
    EXPECT_THROW(static_cast<void>(list.back()), std::underflow_error);
}

TYPED_TEST(ListTest, RemoveValueUpdatesHeadAndTail) {
    TypeParam list;
    for (const char* s : {"a", "b", "c"}) list.pushBack(s);
    EXPECT_TRUE(list.removeValue("c"));
    EXPECT_EQ(list.back(), "b");
    EXPECT_TRUE(list.removeValue("a"));
    EXPECT_EQ(list.front(), "b");
    EXPECT_FALSE(list.removeValue("zzz"));
    EXPECT_TRUE(list.removeValue("b"));
    EXPECT_TRUE(list.empty());
    list.pushBack("new");   // голова и хвост должны быть сброшены
    EXPECT_EQ(list.front(), "new");
    EXPECT_EQ(list.back(), "new");
}

TYPED_TEST(ListTest, ContainsAndAt) {
    TypeParam list;
    for (int i = 0; i < 10; i++) list.pushBack(std::to_string(i));
    EXPECT_TRUE(list.contains("7"));
    EXPECT_FALSE(list.contains("70"));
    EXPECT_EQ(list.at(0), "0");
    EXPECT_EQ(list.at(3), "3");
    EXPECT_EQ(list.at(8), "8");
    EXPECT_THROW(static_cast<void>(list.at(10)), std::out_of_range);
}

TYPED_TEST(ListTest, CopyMoveAndAssign) {
    TypeParam list;
    list.pushBack("x");
    list.pushBack("y");
    TypeParam copy(list);
    copy.popFront();
    EXPECT_EQ(list.size(), 2U);
    TypeParam moved(std::move(copy));
    EXPECT_EQ(moved.toVector(), (Strings{"y"}));
    TypeParam assigned;
    assigned = list;
    EXPECT_EQ(assigned.toVector(), list.toVector());
    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(assigned.size(), 2U);
}

TEST(DoublyListTest, ReversedTraversal) {
    ds::DoublyList list;
    for (const char* s : {"a", "b", "c"}) list.pushBack(s);
    EXPECT_EQ(list.toVectorReversed(), (Strings{"c", "b", "a"}));
    EXPECT_EQ(list.typeName(), "doubly_list");
}

TEST(SinglyListTest, TypeNameAndSingleElementPopBack) {
    ds::SinglyList list;
    list.pushBack("only");
    EXPECT_EQ(list.popBack(), "only");
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.typeName(), "singly_list");
}
