#pragma once

#include "ds/container.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace ds {

// Хеш-таблица «строка -> строка» с разрешением коллизий методом цепочек
// (из ЛР2). Хеш-функция FNV-1a, таблица удваивается при загрузке выше 0,75.
// Средняя сложность put/get/remove — O(1).
class HashTable final : public Container {
public:
    explicit HashTable(std::size_t bucketCount = 16);
    HashTable(const HashTable& other);
    HashTable(HashTable&& other) noexcept;
    HashTable& operator=(HashTable other) noexcept;
    ~HashTable() override;

    bool put(const std::string& key, const std::string& value);   // true — новый ключ
    [[nodiscard]] std::optional<std::string> get(const std::string& key) const;
    [[nodiscard]] bool contains(const std::string& key) const;
    bool remove(const std::string& key);
    [[nodiscard]] std::vector<std::string> keys() const;

    [[nodiscard]] std::size_t size() const override;
    [[nodiscard]] std::size_t bucketCount() const;
    [[nodiscard]] double loadFactor() const;
    void clear() override;
    // Пары ключ, значение подряд: k1, v1, k2, v2, ...
    [[nodiscard]] std::vector<std::string> toVector() const override;
    [[nodiscard]] std::string typeName() const override;

    [[nodiscard]] static std::uint64_t hash(const std::string& key);

    friend void swap(HashTable& a, HashTable& b) noexcept;

protected:
    void fromVector(const std::vector<std::string>& items) override;

private:
    struct Node {
        std::string key;
        std::string value;
        Node* next = nullptr;
    };

    [[nodiscard]] std::size_t index(const std::string& key) const;
    [[nodiscard]] Node* findNode(const std::string& key) const;
    void rehash(std::size_t newBucketCount);
    void releaseBuckets();

    std::vector<Node*> buckets_;
    std::size_t size_ = 0;
};

}  // namespace ds
