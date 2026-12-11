#pragma once

#include "ds/container.h"

#include <cstddef>
#include <string>
#include <vector>

namespace ds {

// Полное бинарное дерево (вариант дерева ЛР1). Все уровни, кроме последнего,
// заполнены, последний заполняется слева направо. Узлы связаны указателями;
// позиция нового узла вычисляется по двоичной записи его номера, поэтому
// вставка выполняется за O(log n) без вспомогательной очереди.
class CompleteBinaryTree final : public Container {
public:
    CompleteBinaryTree() = default;
    CompleteBinaryTree(const CompleteBinaryTree& other);
    CompleteBinaryTree(CompleteBinaryTree&& other) noexcept;
    CompleteBinaryTree& operator=(CompleteBinaryTree other) noexcept;
    ~CompleteBinaryTree() override;

    void insert(const std::string& value);
    // Удаление: значение заменяется значением последнего узла, последний узел
    // удаляется — дерево остаётся полным.
    bool remove(const std::string& value);
    [[nodiscard]] bool contains(const std::string& value) const;
    [[nodiscard]] std::size_t height() const;
    [[nodiscard]] bool isComplete() const;

    [[nodiscard]] std::vector<std::string> levelOrder() const;
    [[nodiscard]] std::vector<std::string> preorder() const;
    [[nodiscard]] std::vector<std::string> inorder() const;
    [[nodiscard]] std::vector<std::string> postorder() const;

    [[nodiscard]] std::size_t size() const override;
    void clear() override;
    [[nodiscard]] std::vector<std::string> toVector() const override;   // по уровням
    [[nodiscard]] std::string typeName() const override;

    friend void swap(CompleteBinaryTree& a, CompleteBinaryTree& b) noexcept;

protected:
    void fromVector(const std::vector<std::string>& items) override;

private:
    struct Node {
        std::string value;
        Node* left = nullptr;
        Node* right = nullptr;
    };

    // Узел с номером position (нумерация с 1 по уровням).
    [[nodiscard]] Node* nodeAt(std::size_t position) const;
    [[nodiscard]] Node* findNode(const std::string& value) const;
    static void destroy(Node* node);
    static void preorderRec(const Node* node, std::vector<std::string>& out);
    static void inorderRec(const Node* node, std::vector<std::string>& out);
    static void postorderRec(const Node* node, std::vector<std::string>& out);

    Node* root_ = nullptr;
    std::size_t size_ = 0;
};

}  // namespace ds
