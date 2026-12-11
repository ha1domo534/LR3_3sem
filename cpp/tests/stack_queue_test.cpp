#include "ds/queue.h"
#include "ds/stack.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

using Strings = std::vector<std::string>;

TEST(StackTest, LastInFirstOut) {
    ds::Stack s;
    s.push("1");
    s.push("2");
    s.push("3");
    EXPECT_EQ(s.top(), "3");
    EXPECT_EQ(s.toVector(), (Strings{"3", "2", "1"}));
    EXPECT_EQ(s.pop(), "3");
    EXPECT_EQ(s.pop(), "2");
    EXPECT_EQ(s.size(), 1U);
    EXPECT_EQ(s.typeName(), "stack");
}

TEST(StackTest, EmptyStackThrows) {
    ds::Stack s;
    EXPECT_THROW(s.pop(), std::underflow_error);
    EXPECT_THROW(static_cast<void>(s.top()), std::underflow_error);
    s.push("x");
    s.clear();
    EXPECT_TRUE(s.empty());
}

TEST(QueueTest, FirstInFirstOut) {
    ds::Queue q;
    q.push("a");
    q.push("b");
    q.push("c");
    EXPECT_EQ(q.front(), "a");
    EXPECT_EQ(q.back(), "c");
    EXPECT_EQ(q.pop(), "a");
    EXPECT_EQ(q.toVector(), (Strings{"b", "c"}));
    EXPECT_EQ(q.typeName(), "queue");
}

TEST(QueueTest, EmptyQueueThrows) {
    ds::Queue q;
    EXPECT_THROW(q.pop(), std::underflow_error);
    EXPECT_THROW(static_cast<void>(q.front()), std::underflow_error);
    EXPECT_THROW(static_cast<void>(q.back()), std::underflow_error);
    q.push("x");
    q.clear();
    EXPECT_EQ(q.size(), 0U);
}
