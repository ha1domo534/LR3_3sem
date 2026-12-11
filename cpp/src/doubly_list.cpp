#include "ds/doubly_list.h"

#include <stdexcept>
#include <utility>

namespace ds {

DoublyList::DoublyList(const DoublyList& other) : Container(other) {
    for (Node* p = other.head_; p; p = p->next) pushBack(p->value);
}

DoublyList::DoublyList(DoublyList&& other) noexcept
    : Container(other),
      head_(std::exchange(other.head_, nullptr)),
      tail_(std::exchange(other.tail_, nullptr)),
      size_(std::exchange(other.size_, 0)) {}

DoublyList& DoublyList::operator=(DoublyList other) noexcept {
    swap(*this, other);
    return *this;
}

DoublyList::~DoublyList() {
    clear();
}

void swap(DoublyList& a, DoublyList& b) noexcept {
    using std::swap;
    swap(a.head_, b.head_);
    swap(a.tail_, b.tail_);
    swap(a.size_, b.size_);
}

void DoublyList::pushFront(const std::string& value) {
    Node* node = new Node{value, nullptr, head_};
    if (head_) head_->prev = node;
    else tail_ = node;
    head_ = node;
    size_++;
}

void DoublyList::pushBack(const std::string& value) {
    Node* node = new Node{value, tail_, nullptr};
    if (tail_) tail_->next = node;
    else head_ = node;
    tail_ = node;
    size_++;
}

DoublyList::Node* DoublyList::findNode(const std::string& value) const {
    for (Node* p = head_; p; p = p->next) {
        if (p->value == value) return p;
    }
    return nullptr;
}

bool DoublyList::insertAfter(const std::string& target, const std::string& value) {
    Node* p = findNode(target);
    if (!p) return false;
    if (p == tail_) {
        pushBack(value);
        return true;
    }
    Node* node = new Node{value, p, p->next};
    p->next->prev = node;
    p->next = node;
    size_++;
    return true;
}

bool DoublyList::insertBefore(const std::string& target, const std::string& value) {
    Node* p = findNode(target);
    if (!p) return false;
    if (p == head_) {
        pushFront(value);
        return true;
    }
    Node* node = new Node{value, p->prev, p};
    p->prev->next = node;
    p->prev = node;
    size_++;
    return true;
}

void DoublyList::unlink(Node* node) {
    if (node->prev) node->prev->next = node->next;
    else head_ = node->next;
    if (node->next) node->next->prev = node->prev;
    else tail_ = node->prev;
    delete node;
    size_--;
}

std::string DoublyList::popFront() {
    if (!head_) throw std::underflow_error("DoublyList: popFront on empty list");
    std::string value = std::move(head_->value);
    unlink(head_);
    return value;
}

std::string DoublyList::popBack() {
    if (!tail_) throw std::underflow_error("DoublyList: popBack on empty list");
    std::string value = std::move(tail_->value);
    unlink(tail_);
    return value;
}

bool DoublyList::removeValue(const std::string& value) {
    Node* p = findNode(value);
    if (!p) return false;
    unlink(p);
    return true;
}

bool DoublyList::contains(const std::string& value) const {
    return findNode(value) != nullptr;
}

const std::string& DoublyList::front() const {
    if (!head_) throw std::underflow_error("DoublyList: empty");
    return head_->value;
}

const std::string& DoublyList::back() const {
    if (!tail_) throw std::underflow_error("DoublyList: empty");
    return tail_->value;
}

const std::string& DoublyList::at(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("DoublyList: index out of range");
    // Идём с ближайшего конца.
    if (index < size_ / 2) {
        Node* p = head_;
        for (std::size_t i = 0; i < index; i++) p = p->next;
        return p->value;
    }
    Node* p = tail_;
    for (std::size_t i = size_ - 1; i > index; i--) p = p->prev;
    return p->value;
}

std::vector<std::string> DoublyList::toVectorReversed() const {
    std::vector<std::string> out;
    out.reserve(size_);
    for (Node* p = tail_; p; p = p->prev) out.push_back(p->value);
    return out;
}

std::size_t DoublyList::size() const {
    return size_;
}

void DoublyList::clear() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

std::vector<std::string> DoublyList::toVector() const {
    std::vector<std::string> out;
    out.reserve(size_);
    for (Node* p = head_; p; p = p->next) out.push_back(p->value);
    return out;
}

std::string DoublyList::typeName() const {
    return "doubly_list";
}

void DoublyList::fromVector(const std::vector<std::string>& items) {
    for (const std::string& item : items) pushBack(item);
}

}  // namespace ds
