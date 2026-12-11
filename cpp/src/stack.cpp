#include "ds/stack.h"

#include <stdexcept>

namespace ds {

void Stack::push(const std::string& value) {
    items_.pushFront(value);
}

std::string Stack::pop() {
    if (items_.empty()) throw std::underflow_error("Stack: pop on empty stack");
    return items_.popFront();
}

const std::string& Stack::top() const {
    if (items_.empty()) throw std::underflow_error("Stack: top on empty stack");
    return items_.front();
}

std::size_t Stack::size() const {
    return items_.size();
}

void Stack::clear() {
    items_.clear();
}

std::vector<std::string> Stack::toVector() const {
    return items_.toVector();
}

std::string Stack::typeName() const {
    return "stack";
}

void Stack::fromVector(const std::vector<std::string>& items) {
    // items идут от вершины ко дну, поэтому кладём с конца.
    for (auto it = items.rbegin(); it != items.rend(); ++it) push(*it);
}

}  // namespace ds
