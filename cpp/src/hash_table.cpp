#include "ds/hash_table.h"

#include <stdexcept>
#include <utility>

namespace ds {

HashTable::HashTable(std::size_t bucketCount) : buckets_(bucketCount > 0 ? bucketCount : 16, nullptr) {}

HashTable::HashTable(const HashTable& other) : Container(other), buckets_(other.buckets_.size(), nullptr) {
    for (Node* head : other.buckets_) {
        for (Node* p = head; p; p = p->next) put(p->key, p->value);
    }
}

HashTable::HashTable(HashTable&& other) noexcept
    : Container(other), buckets_(std::move(other.buckets_)), size_(std::exchange(other.size_, 0)) {
    other.buckets_.clear();   // перемещённый объект пуст, корзины выделятся при первой вставке
}

HashTable& HashTable::operator=(HashTable other) noexcept {
    swap(*this, other);
    return *this;
}

HashTable::~HashTable() {
    releaseBuckets();
}

void swap(HashTable& a, HashTable& b) noexcept {
    using std::swap;
    swap(a.buckets_, b.buckets_);
    swap(a.size_, b.size_);
}

std::uint64_t HashTable::hash(const std::string& key) {
    std::uint64_t h = 1469598103934665603ULL;
    for (unsigned char c : key) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    return h;
}

std::size_t HashTable::index(const std::string& key) const {
    return static_cast<std::size_t>(hash(key) % buckets_.size());
}

HashTable::Node* HashTable::findNode(const std::string& key) const {
    if (buckets_.empty()) return nullptr;
    for (Node* p = buckets_[index(key)]; p; p = p->next) {
        if (p->key == key) return p;
    }
    return nullptr;
}

bool HashTable::put(const std::string& key, const std::string& value) {
    if (Node* existing = findNode(key)) {
        existing->value = value;
        return false;
    }
    if (buckets_.empty()) buckets_.assign(16, nullptr);
    if ((size_ + 1) * 4 > buckets_.size() * 3) rehash(buckets_.size() * 2);
    Node*& head = buckets_[index(key)];
    head = new Node{key, value, head};
    size_++;
    return true;
}

std::optional<std::string> HashTable::get(const std::string& key) const {
    if (Node* n = findNode(key)) return n->value;
    return std::nullopt;
}

bool HashTable::contains(const std::string& key) const {
    return findNode(key) != nullptr;
}

bool HashTable::remove(const std::string& key) {
    if (buckets_.empty()) return false;
    Node*& head = buckets_[index(key)];
    Node* prev = nullptr;
    for (Node* p = head; p; prev = p, p = p->next) {
        if (p->key != key) continue;
        if (prev) prev->next = p->next;
        else head = p->next;
        delete p;
        size_--;
        return true;
    }
    return false;
}

std::vector<std::string> HashTable::keys() const {
    std::vector<std::string> out;
    out.reserve(size_);
    for (Node* head : buckets_) {
        for (Node* p = head; p; p = p->next) out.push_back(p->key);
    }
    return out;
}

void HashTable::rehash(std::size_t newBucketCount) {
    std::vector<Node*> old(newBucketCount, nullptr);
    old.swap(buckets_);
    for (Node* head : old) {
        while (head) {
            Node* next = head->next;
            Node*& slot = buckets_[index(head->key)];
            head->next = slot;
            slot = head;
            head = next;
        }
    }
}

void HashTable::releaseBuckets() {
    for (Node*& head : buckets_) {
        while (head) {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }
    size_ = 0;
}

std::size_t HashTable::size() const {
    return size_;
}

std::size_t HashTable::bucketCount() const {
    return buckets_.size();
}

double HashTable::loadFactor() const {
    return buckets_.empty() ? 0.0 : static_cast<double>(size_) / static_cast<double>(buckets_.size());
}

void HashTable::clear() {
    releaseBuckets();
}

std::vector<std::string> HashTable::toVector() const {
    std::vector<std::string> out;
    out.reserve(size_ * 2);
    for (Node* head : buckets_) {
        for (Node* p = head; p; p = p->next) {
            out.push_back(p->key);
            out.push_back(p->value);
        }
    }
    return out;
}

std::string HashTable::typeName() const {
    return "hash_table";
}

void HashTable::fromVector(const std::vector<std::string>& items) {
    if (items.size() % 2 != 0) throw std::runtime_error("HashTable: odd number of items");
    for (std::size_t i = 0; i < items.size(); i += 2) put(items[i], items[i + 1]);
}

}  // namespace ds
