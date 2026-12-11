#include "ds/array.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>

using ds::Array;

TEST(ArrayTest, StartsEmpty) {
    Array a;
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.size(), 0U);
    EXPECT_EQ(a.typeName(), "array");
}

TEST(ArrayTest, PushBackGrowsCapacity) {
    Array a;
    for (int i = 0; i < 100; i++) a.pushBack(std::to_string(i));
    EXPECT_EQ(a.size(), 100U);
    EXPECT_GE(a.capacity(), 100U);
    EXPECT_EQ(a.at(0), "0");
    EXPECT_EQ(a[99], "99");
}

TEST(ArrayTest, InsertAtBeginningMiddleAndEnd) {
    Array a;
    a.pushBack("b");
    a.insert(0, "a");
    a.insert(2, "d");
    a.insert(2, "c");
    EXPECT_EQ(a.toVector(), (std::vector<std::string>{"a", "b", "c", "d"}));
    EXPECT_THROW(a.insert(10, "x"), std::out_of_range);
}

TEST(ArrayTest, EraseShiftsElements) {
    Array a;
    for (const char* s : {"a", "b", "c"}) a.pushBack(s);
    a.erase(1);
    EXPECT_EQ(a.toVector(), (std::vector<std::string>{"a", "c"}));
    a.erase(1);
    a.erase(0);
    EXPECT_TRUE(a.empty());
    EXPECT_THROW(a.erase(0), std::out_of_range);
}

TEST(ArrayTest, SetAndFind) {
    Array a;
    a.pushBack("x");
    a.pushBack("y");
    a.set(1, "z");
    EXPECT_EQ(a.at(1), "z");
    EXPECT_EQ(a.find("z"), 1);
    EXPECT_EQ(a.find("missing"), -1);
    EXPECT_THROW(a.set(5, "q"), std::out_of_range);
    EXPECT_THROW(static_cast<void>(a.at(2)), std::out_of_range);
}

TEST(ArrayTest, CopyIsDeepAndMoveTransfers) {
    Array a;
    a.pushBack("one");
    Array copy(a);
    copy.set(0, "changed");
    EXPECT_EQ(a.at(0), "one");

    Array moved(std::move(copy));
    EXPECT_EQ(moved.at(0), "changed");

    Array assigned;
    assigned = a;
    EXPECT_EQ(assigned.toVector(), a.toVector());
}

TEST(ArrayTest, ClearResetsState) {
    Array a;
    for (int i = 0; i < 10; i++) a.pushBack("v");
    a.clear();
    EXPECT_TRUE(a.empty());
    a.pushBack("again");
    EXPECT_EQ(a.size(), 1U);
}

TEST(ArrayTest, MovedFromObjectIsUsable) {
    Array a;
    a.pushBack("x");
    Array b(std::move(a));
    a.pushBack("y");   // NOLINT(bugprone-use-after-move): проверяем восстановление после перемещения
    EXPECT_EQ(a.size(), 1U);
}
