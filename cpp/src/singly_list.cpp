#include "ds/singly_list.h"

#include <stdexcept>
#include <utility>

namespace ds {

SinglyList::SinglyList(const SinglyList& other) : Container(other) {
    for (Node* p = other.head_; p; p = p->next) pushBack(p->value);
}

SinglyList::SinglyList(SinglyList&& other) noexcept
    : Container(other),
      head_(std::exchange(other.head_, nullptr)),
      tail_(std::exchange(other.tail_, nullptr)),
      size_(std::exchange(other.size_, 0)) {}

SinglyList& SinglyList::operator=(SinglyList other) noexcept {
    swap(*this, other);
    return *this;
}

SinglyList::~SinglyList() {
    clear();
}

void swap(SinglyList& a, SinglyList& b) noexcept {
    using std::swap;
    swap(a.head_, b.head_);
    swap(a.tail_, b.tail_);
    swap(a.size_, b.size_);
}

void SinglyList::pushFront(const std::string& value) {
    head_ = new Node{value, head_};
    if (!tail_) tail_ = head_;
    size_++;
}

void SinglyList::pushBack(const std::string& value) {
    Node* node = new Node{value, nullptr};
    if (tail_) tail_->next = node;
    else head_ = node;
    tail_ = node;
    size_++;
}

bool SinglyList::insertAfter(const std::string& target, const std::string& value) {
    for (Node* p = head_; p; p = p->next) {
        if (p->value == target) {
            p->next = new Node{value, p->next};
            if (tail_ == p) tail_ = p->next;
            size_++;
            return true;
        }
    }
    return false;
}

bool SinglyList::insertBefore(const std::string& target, const std::string& value) {
    if (head_ && head_->value == target) {
        pushFront(value);
        return true;
    }
    for (Node* p = head_; p && p->next; p = p->next) {
        if (p->next->value == target) {
            p->next = new Node{value, p->next};
            size_++;
            return true;
        }
    }
    return false;
}

std::string SinglyList::popFront() {
    if (!head_) throw std::underflow_error("SinglyList: popFront on empty list");
    Node* old = head_;
    std::string value = std::move(old->value);
    head_ = old->next;
    if (!head_) tail_ = nullptr;
    delete old;
    size_--;
    return value;
}

std::string SinglyList::popBack() {
    if (!head_) throw std::underflow_error("SinglyList: popBack on empty list");
    if (head_ == tail_) return popFront();
    Node* p = head_;
    while (p->next != tail_) p = p->next;
    std::string value = std::move(tail_->value);
    delete tail_;
    tail_ = p;
    tail_->next = nullptr;
    size_--;
    return value;
}

bool SinglyList::removeValue(const std::string& value) {
    Node* prev = nullptr;
    for (Node* p = head_; p; prev = p, p = p->next) {
        if (p->value != value) continue;
        if (prev) prev->next = p->next;
        else head_ = p->next;
        if (tail_ == p) tail_ = prev;
        delete p;
        size_--;
        return true;
    }
    return false;
}

bool SinglyList::contains(const std::string& value) const {
    for (Node* p = head_; p; p = p->next) {
        if (p->value == value) return true;
    }
    return false;
}

const std::string& SinglyList::front() const {
    if (!head_) throw std::underflow_error("SinglyList: empty");
    return head_->value;
}

const std::string& SinglyList::back() const {
    if (!tail_) throw std::underflow_error("SinglyList: empty");
    return tail_->value;
}

const std::string& SinglyList::at(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("SinglyList: index out of range");
    Node* p = head_;
    for (std::size_t i = 0; i < index; i++) p = p->next;
    return p->value;
}

std::size_t SinglyList::size() const {
    return size_;
}

void SinglyList::clear() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

std::vector<std::string> SinglyList::toVector() const {
    std::vector<std::string> out;
    out.reserve(size_);
    for (Node* p = head_; p; p = p->next) out.push_back(p->value);
    return out;
}

std::string SinglyList::typeName() const {
    return "singly_list";
}

void SinglyList::fromVector(const std::vector<std::string>& items) {
    for (const std::string& item : items) pushBack(item);
}

}  // namespace ds
