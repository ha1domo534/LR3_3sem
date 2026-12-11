#pragma once

#include "ds/container.h"

#include <cstddef>
#include <string>
#include <vector>

namespace ds {

// Двусвязный список строк: добавление и удаление в обоих концах O(1).
class DoublyList final : public Container {
public:
    DoublyList() = default;
    DoublyList(const DoublyList& other);
    DoublyList(DoublyList&& other) noexcept;
    DoublyList& operator=(DoublyList other) noexcept;
    ~DoublyList() override;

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
    [[nodiscard]] std::vector<std::string> toVectorReversed() const;

    [[nodiscard]] std::size_t size() const override;
    void clear() override;
    [[nodiscard]] std::vector<std::string> toVector() const override;
    [[nodiscard]] std::string typeName() const override;

    friend void swap(DoublyList& a, DoublyList& b) noexcept;

protected:
    void fromVector(const std::vector<std::string>& items) override;

private:
    struct Node {
        std::string value;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    [[nodiscard]] Node* findNode(const std::string& value) const;
    void unlink(Node* node);

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
};

}  // namespace ds
