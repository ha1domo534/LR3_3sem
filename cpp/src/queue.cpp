#include "ds/queue.h"

#include <stdexcept>

namespace ds {

void Queue::push(const std::string& value) {
    items_.pushBack(value);
}

std::string Queue::pop() {
    if (items_.empty()) throw std::underflow_error("Queue: pop on empty queue");
    return items_.popFront();
}

const std::string& Queue::front() const {
    if (items_.empty()) throw std::underflow_error("Queue: empty");
    return items_.front();
}

const std::string& Queue::back() const {
    if (items_.empty()) throw std::underflow_error("Queue: empty");
    return items_.back();
}

std::size_t Queue::size() const {
    return items_.size();
}

void Queue::clear() {
    items_.clear();
}

std::vector<std::string> Queue::toVector() const {
    return items_.toVector();
}

std::string Queue::typeName() const {
    return "queue";
}

void Queue::fromVector(const std::vector<std::string>& items) {
    for (const std::string& item : items) push(item);
}

}  // namespace ds
