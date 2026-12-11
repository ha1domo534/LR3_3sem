#pragma once

#include "ds/container.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace ds {

// Динамический массив строк с удвоением ёмкости.
// Доступ по индексу O(1), добавление в конец амортизированно O(1),
// вставка и удаление в середине O(n).
class Array final : public Container {
public:
    Array();
    Array(const Array& other);
    Array(Array&& other) noexcept;
    Array& operator=(Array other) noexcept;   // copy-and-swap
    ~Array() override = default;

    void pushBack(const std::string& value);
    void insert(std::size_t index, const std::string& value);   // index <= size()
    void erase(std::size_t index);
    void set(std::size_t index, const std::string& value);
    [[nodiscard]] const std::string& at(std::size_t index) const;
    [[nodiscard]] const std::string& operator[](std::size_t index) const;
    [[nodiscard]] long long find(const std::string& value) const;   // -1, если нет

    [[nodiscard]] std::size_t size() const override;
    [[nodiscard]] std::size_t capacity() const;
    void clear() override;
    [[nodiscard]] std::vector<std::string> toVector() const override;
    [[nodiscard]] std::string typeName() const override;

    friend void swap(Array& a, Array& b) noexcept;

protected:
    void fromVector(const std::vector<std::string>& items) override;

private:
    void grow();
    void checkIndex(std::size_t index) const;

    std::unique_ptr<std::string[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};

}  // namespace ds
