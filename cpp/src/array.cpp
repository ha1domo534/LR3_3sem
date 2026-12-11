#include "ds/array.h"

#include <stdexcept>
#include <utility>

namespace ds {

namespace {
constexpr std::size_t kInitialCapacity = 4;
}

Array::Array() : data_(std::make_unique<std::string[]>(kInitialCapacity)), capacity_(kInitialCapacity) {}

Array::Array(const Array& other)
    : Container(other),
      data_(std::make_unique<std::string[]>(other.capacity_)),
      size_(other.size_),
      capacity_(other.capacity_) {
    for (std::size_t i = 0; i < size_; i++) data_[i] = other.data_[i];
}

Array::Array(Array&& other) noexcept
    : Container(other),
      data_(std::move(other.data_)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

Array& Array::operator=(Array other) noexcept {
    swap(*this, other);
    return *this;
}

void swap(Array& a, Array& b) noexcept {
    using std::swap;
    swap(a.data_, b.data_);
    swap(a.size_, b.size_);
    swap(a.capacity_, b.capacity_);
}

void Array::grow() {
    const std::size_t newCapacity = capacity_ == 0 ? kInitialCapacity : capacity_ * 2;
    auto bigger = std::make_unique<std::string[]>(newCapacity);
    for (std::size_t i = 0; i < size_; i++) bigger[i] = std::move(data_[i]);
    data_ = std::move(bigger);
    capacity_ = newCapacity;
}

void Array::checkIndex(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("Array: index out of range");
}

void Array::pushBack(const std::string& value) {
    if (size_ == capacity_) grow();
    data_[size_++] = value;
}

void Array::insert(std::size_t index, const std::string& value) {
    if (index > size_) throw std::out_of_range("Array: insert position out of range");
    if (size_ == capacity_) grow();
    for (std::size_t i = size_; i > index; i--) data_[i] = std::move(data_[i - 1]);
    data_[index] = value;
    size_++;
}

void Array::erase(std::size_t index) {
    checkIndex(index);
    for (std::size_t i = index; i + 1 < size_; i++) data_[i] = std::move(data_[i + 1]);
    data_[--size_].clear();
}

void Array::set(std::size_t index, const std::string& value) {
    checkIndex(index);
    data_[index] = value;
}

const std::string& Array::at(std::size_t index) const {
    checkIndex(index);
    return data_[index];
}

const std::string& Array::operator[](std::size_t index) const {
    return at(index);
}

long long Array::find(const std::string& value) const {
    for (std::size_t i = 0; i < size_; i++) {
        if (data_[i] == value) return static_cast<long long>(i);
    }
    return -1;
}

std::size_t Array::size() const {
    return size_;
}

std::size_t Array::capacity() const {
    return capacity_;
}

void Array::clear() {
    data_ = std::make_unique<std::string[]>(kInitialCapacity);
    size_ = 0;
    capacity_ = kInitialCapacity;
}

std::vector<std::string> Array::toVector() const {
    return {data_.get(), data_.get() + size_};
}

std::string Array::typeName() const {
    return "array";
}

void Array::fromVector(const std::vector<std::string>& items) {
    for (const std::string& item : items) pushBack(item);
}

}  // namespace ds
