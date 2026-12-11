#include "ds/complete_binary_tree.h"

#include <gtest/gtest.h>

#include <string>
#include <utility>
#include <vector>

using Strings = std::vector<std::string>;

namespace {
ds::CompleteBinaryTree makeTree(int n) {
    ds::CompleteBinaryTree t;
    for (int i = 1; i <= n; i++) t.insert(std::to_string(i));
    return t;
}
}  // namespace

TEST(CompleteBinaryTreeTest, InsertFillsLevelsLeftToRight) {
    auto t = makeTree(7);
    EXPECT_EQ(t.levelOrder(), (Strings{"1", "2", "3", "4", "5", "6", "7"}));
    EXPECT_TRUE(t.isComplete());
    EXPECT_EQ(t.height(), 3U);
}

TEST(CompleteBinaryTreeTest, Traversals) {
    auto t = makeTree(7);
    EXPECT_EQ(t.preorder(), (Strings{"1", "2", "4", "5", "3", "6", "7"}));
    EXPECT_EQ(t.inorder(), (Strings{"4", "2", "5", "1", "6", "3", "7"}));
    EXPECT_EQ(t.postorder(), (Strings{"4", "5", "2", "6", "7", "3", "1"}));
}

TEST(CompleteBinaryTreeTest, StaysCompleteForManySizes) {
    ds::CompleteBinaryTree t;
    for (int i = 1; i <= 200; i++) {
        t.insert(std::to_string(i));
        ASSERT_TRUE(t.isComplete());
        ASSERT_EQ(t.size(), static_cast<std::size_t>(i));
    }
    EXPECT_EQ(t.height(), 8U);
}

TEST(CompleteBinaryTreeTest, RemoveKeepsTreeComplete) {
    auto t = makeTree(10);
    EXPECT_TRUE(t.remove("3"));
    EXPECT_FALSE(t.contains("3"));
    EXPECT_TRUE(t.contains("10"));   // последний узел перенесён на место удалённого
    EXPECT_TRUE(t.isComplete());
    EXPECT_EQ(t.size(), 9U);
    EXPECT_TRUE(t.remove("9"));      // удаление последнего узла
    EXPECT_FALSE(t.remove("missing"));
    while (!t.empty()) {
        ASSERT_TRUE(t.remove(t.levelOrder().front()));
        ASSERT_TRUE(t.isComplete());
    }
    EXPECT_EQ(t.height(), 0U);
    EXPECT_TRUE(t.levelOrder().empty());
}

TEST(CompleteBinaryTreeTest, CopyMoveAndClear) {
    auto t = makeTree(5);
    ds::CompleteBinaryTree copy(t);
    copy.insert("6");
    EXPECT_EQ(t.size(), 5U);
    ds::CompleteBinaryTree moved(std::move(copy));
    EXPECT_EQ(moved.size(), 6U);
    ds::CompleteBinaryTree assigned;
    assigned = t;
    EXPECT_EQ(assigned.levelOrder(), t.levelOrder());
    t.clear();
    EXPECT_TRUE(t.empty());
    EXPECT_FALSE(t.contains("1"));
    EXPECT_EQ(t.typeName(), "complete_binary_tree");
}
