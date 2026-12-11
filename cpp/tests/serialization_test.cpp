#include "ds/array.h"
#include "ds/complete_binary_tree.h"
#include "ds/doubly_list.h"
#include "ds/hash_table.h"
#include "ds/queue.h"
#include "ds/singly_list.h"
#include "ds/stack.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// Строки со всеми видами «неудобных» байтов: пробелы, переводы строк, нули, кириллица.
const std::vector<std::string> kSamples = {"", "plain", "with space", "line\nbreak", std::string("nul\0byte", 8),
                                           "кириллица"};

template <typename T>
std::string roundTripBytes(const T& source, T& target) {
    std::stringstream buffer(std::ios::in | std::ios::out | std::ios::binary);
    source.save(buffer);
    std::string bytes = buffer.str();
    buffer.seekg(0);
    target.load(buffer);
    return bytes;
}

}  // namespace

TEST(SerializationTest, ArrayRoundTrip) {
    ds::Array a, b;
    for (const auto& s : kSamples) a.pushBack(s);
    b.pushBack("old content is replaced");
    roundTripBytes(a, b);
    EXPECT_EQ(b.toVector(), a.toVector());
}

TEST(SerializationTest, ListsStackQueueRoundTrip) {
    ds::SinglyList s1, s2;
    ds::DoublyList d1, d2;
    ds::Stack st1, st2;
    ds::Queue q1, q2;
    for (const auto& s : kSamples) {
        s1.pushBack(s);
        d1.pushBack(s);
        st1.push(s);
        q1.push(s);
    }
    roundTripBytes(s1, s2);
    roundTripBytes(d1, d2);
    roundTripBytes(st1, st2);
    roundTripBytes(q1, q2);
    EXPECT_EQ(s2.toVector(), s1.toVector());
    EXPECT_EQ(d2.toVector(), d1.toVector());
    EXPECT_EQ(st2.toVector(), st1.toVector());
    EXPECT_EQ(st2.top(), st1.top());   // порядок стека сохранён
    EXPECT_EQ(q2.toVector(), q1.toVector());
}

TEST(SerializationTest, HashTableAndTreeRoundTrip) {
    ds::HashTable h1, h2;
    for (const auto& s : kSamples) h1.put(s, "value:" + s);
    roundTripBytes(h1, h2);
    EXPECT_EQ(h2.size(), h1.size());
    for (const auto& s : kSamples) EXPECT_EQ(h2.get(s), "value:" + s);

    ds::CompleteBinaryTree t1, t2;
    for (const auto& s : kSamples) t1.insert(s);
    roundTripBytes(t1, t2);
    EXPECT_EQ(t2.levelOrder(), t1.levelOrder());
}

TEST(SerializationTest, FormatHeaderIsStable) {
    ds::Stack s;
    s.push("ab");
    std::ostringstream out(std::ios::binary);
    s.save(out);
    const std::string bytes = out.str();
    // "DSB1" + длина типа (5) + "stack" + N=1 (8 байт) + длина 2 (8 байт) + "ab"
    ASSERT_EQ(bytes.size(), 4U + 1 + 5 + 8 + 8 + 2);
    EXPECT_EQ(bytes.substr(0, 4), "DSB1");
    EXPECT_EQ(bytes.substr(5, 5), "stack");
    EXPECT_EQ(bytes.substr(bytes.size() - 2), "ab");
}

TEST(SerializationTest, RejectsCorruptedOrForeignData) {
    ds::Array a;
    a.pushBack("keep");

    std::istringstream badMagic("XXXX");
    EXPECT_THROW(a.load(badMagic), std::runtime_error);

    ds::Stack s;
    s.push("x");
    std::stringstream stackBytes;
    s.save(stackBytes);
    EXPECT_THROW(a.load(stackBytes), std::runtime_error);   // чужой тип

    ds::Array full;
    full.pushBack("hello");
    std::ostringstream out;
    full.save(out);
    const std::string bytes = out.str();
    for (std::size_t cut : {std::size_t{4}, std::size_t{5}, std::size_t{12}, bytes.size() - 1}) {
        std::istringstream truncated(bytes.substr(0, cut));
        EXPECT_THROW(a.load(truncated), std::runtime_error) << "cut at " << cut;
    }
    EXPECT_EQ(a.toVector(), (std::vector<std::string>{"keep"}));   // при ошибке данные не изменились

    std::string huge = bytes.substr(0, 10) + std::string(8, '\xFF');
    std::istringstream hugeCount(huge);
    EXPECT_THROW(a.load(hugeCount), std::runtime_error);

    std::string longItem = bytes.substr(0, 18) + std::string(8, '\x7F');
    std::istringstream hugeItem(longItem);
    EXPECT_THROW(a.load(hugeItem), std::runtime_error);
}

TEST(SerializationTest, HashTableRejectsOddItemCount) {
    ds::Array a;
    a.pushBack("lonely-key");
    std::stringstream buffer;
    a.save(buffer);
    std::string bytes = buffer.str();
    // Подменяем имя типа на "hash_table" той же длины нельзя, поэтому собираем заголовок вручную.
    std::string forged = "DSB1";
    forged += static_cast<char>(10);
    forged += "hash_table";
    forged += bytes.substr(10);
    std::istringstream in(forged);
    ds::HashTable h;
    EXPECT_THROW(h.load(in), std::runtime_error);
}

TEST(SerializationTest, FileRoundTripAndMissingFile) {
    const std::string path = ::testing::TempDir() + "ds_queue.bin";
    ds::Queue q1, q2;
    q1.push("first");
    q1.push("second");
    q1.saveToFile(path);
    q2.loadFromFile(path);
    EXPECT_EQ(q2.toVector(), q1.toVector());
    std::remove(path.c_str());
    EXPECT_THROW(q2.loadFromFile(path), std::runtime_error);
    EXPECT_THROW(q1.saveToFile("/nonexistent-dir/x.bin"), std::runtime_error);
}

TEST(SerializationTest, PolymorphicSaveThroughInterface) {
    std::vector<std::unique_ptr<ds::Container>> all;
    all.push_back(std::make_unique<ds::Array>());
    all.push_back(std::make_unique<ds::Stack>());
    all.push_back(std::make_unique<ds::Queue>());
    for (auto& c : all) {
        std::ostringstream out;
        c->save(out);
        EXPECT_EQ(out.str().substr(0, 4), "DSB1");
        EXPECT_TRUE(c->empty());
    }
}
