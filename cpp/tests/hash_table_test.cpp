#include "ds/hash_table.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>

TEST(HashTableTest, PutGetReplace) {
    ds::HashTable t;
    EXPECT_TRUE(t.put("a", "1"));
    EXPECT_FALSE(t.put("a", "2"));   // замена значения
    EXPECT_EQ(t.get("a"), "2");
    EXPECT_FALSE(t.get("b").has_value());
    EXPECT_EQ(t.size(), 1U);
}

TEST(HashTableTest, RemoveAndContains) {
    ds::HashTable t;
    t.put("x", "1");
    t.put("y", "2");
    EXPECT_TRUE(t.contains("x"));
    EXPECT_TRUE(t.remove("x"));
    EXPECT_FALSE(t.remove("x"));
    EXPECT_FALSE(t.contains("x"));
    EXPECT_EQ(t.size(), 1U);
}

TEST(HashTableTest, GrowsAndKeepsLoadFactorBelowThreshold) {
    ds::HashTable t(4);
    for (int i = 0; i < 1000; i++) t.put("k" + std::to_string(i), std::to_string(i));
    EXPECT_EQ(t.size(), 1000U);
    EXPECT_LE(t.loadFactor(), 0.75);
    EXPECT_GE(t.bucketCount(), 1000U * 4 / 3);
    for (int i = 0; i < 1000; i++) EXPECT_EQ(t.get("k" + std::to_string(i)), std::to_string(i));
}

TEST(HashTableTest, ZeroBucketsFallsBackToDefault) {
    ds::HashTable t(0);
    EXPECT_EQ(t.bucketCount(), 16U);
}

TEST(HashTableTest, KeysListsEveryKeyOnce) {
    ds::HashTable t;
    for (const char* k : {"b", "a", "c"}) t.put(k, "v");
    auto keys = t.keys();
    std::sort(keys.begin(), keys.end());
    EXPECT_EQ(keys, (std::vector<std::string>{"a", "b", "c"}));
}

TEST(HashTableTest, HashIsDeterministicAndOrderSensitive) {
    EXPECT_EQ(ds::HashTable::hash("abc"), ds::HashTable::hash("abc"));
    EXPECT_NE(ds::HashTable::hash("ab"), ds::HashTable::hash("ba"));
}

TEST(HashTableTest, MatchesStdUnorderedMapOnRandomOperations) {
    ds::HashTable t;
    std::unordered_map<std::string, std::string> ref;
    std::mt19937 rng(42);
    for (int i = 0; i < 20000; i++) {
        const std::string key = std::to_string(rng() % 500);
        switch (rng() % 3) {
            case 0: {
                const std::string value = std::to_string(rng());
                t.put(key, value);
                ref[key] = value;
                break;
            }
            case 1:
                EXPECT_EQ(t.remove(key), ref.erase(key) == 1);
                break;
            default: {
                auto it = ref.find(key);
                auto got = t.get(key);
                ASSERT_EQ(got.has_value(), it != ref.end());
                if (got) EXPECT_EQ(*got, it->second);
            }
        }
    }
    EXPECT_EQ(t.size(), ref.size());
}

TEST(HashTableTest, CopyMoveAndClear) {
    ds::HashTable t;
    t.put("k", "v");
    ds::HashTable copy(t);
    copy.put("k", "changed");
    EXPECT_EQ(t.get("k"), "v");
    ds::HashTable moved(std::move(copy));
    EXPECT_EQ(moved.get("k"), "changed");
    ds::HashTable assigned;
    assigned = t;
    EXPECT_EQ(assigned.get("k"), "v");
    t.clear();
    EXPECT_TRUE(t.empty());
    EXPECT_EQ(assigned.size(), 1U);
    EXPECT_EQ(t.typeName(), "hash_table");
}

TEST(HashTableTest, MovedFromTableIsEmptyAndUsable) {
    ds::HashTable t;
    t.put("a", "1");
    ds::HashTable target(std::move(t));
    // NOLINTBEGIN(bugprone-use-after-move): проверяем состояние после перемещения
    EXPECT_TRUE(t.empty());
    EXPECT_FALSE(t.contains("a"));
    EXPECT_FALSE(t.remove("a"));
    EXPECT_EQ(t.loadFactor(), 0.0);
    EXPECT_TRUE(t.put("b", "2"));
    EXPECT_EQ(t.get("b"), "2");
    // NOLINTEND(bugprone-use-after-move)
    EXPECT_EQ(target.get("a"), "1");
}
