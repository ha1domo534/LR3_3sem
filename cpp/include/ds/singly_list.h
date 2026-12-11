#pragma once

#include "ds/container.h"

#include <cstddef>
#include <string>
#include <vector>

namespace ds {

// Односвязный список строк. Хранит указатели на голову и хвост,
// поэтому добавление в оба конца O(1); удаление с конца O(n).
class SinglyList final : public Container {
public:
    SinglyList() = default;
    SinglyList(const SinglyList& other);
    SinglyList(SinglyList&& other) noexcept;
    SinglyList& operator=(SinglyList other) noexcept;
    ~SinglyList() override;

    void pushFront(const std::string& value);
    void pushBack(const std::string& value);
    bool insertAfter(const std::string& target, const std::string& value);
    bool insertBefore(const std::string& target, const std::string& value);
    std::string popFront();
    std::string popBack();
    bool removeValue(const std::string& value);

    [[nodiscard]] bool contains(const std::string& value) const;
    [[nodiscard]] const std::string& front() const;
    [[nodiscard]] const std::string& back() const;
    [[nodiscard]] const std::string& at(std::size_t index) const;

    [[nodiscard]] std::size_t size() const override;
    void clear() override;
    [[nodiscard]] std::vector<std::string> toVector() const override;
    [[nodiscard]] std::string typeName() const override;

    friend void swap(SinglyList& a, SinglyList& b) noexcept;

protected:
    void fromVector(const std::vector<std::string>& items) override;

private:
    struct Node {
        std::string value;
        Node* next = nullptr;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};

}  // namespace ds
