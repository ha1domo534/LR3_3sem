#include "ds/complete_binary_tree.h"

#include "ds/queue.h"

#include <deque>
#include <utility>

namespace ds {

CompleteBinaryTree::CompleteBinaryTree(const CompleteBinaryTree& other) : Container(other) {
    for (const std::string& v : other.levelOrder()) insert(v);
}

CompleteBinaryTree::CompleteBinaryTree(CompleteBinaryTree&& other) noexcept
    : Container(other), root_(std::exchange(other.root_, nullptr)), size_(std::exchange(other.size_, 0)) {}

CompleteBinaryTree& CompleteBinaryTree::operator=(CompleteBinaryTree other) noexcept {
    swap(*this, other);
    return *this;
}

CompleteBinaryTree::~CompleteBinaryTree() {
    destroy(root_);
}

void swap(CompleteBinaryTree& a, CompleteBinaryTree& b) noexcept {
    using std::swap;
    swap(a.root_, b.root_);
    swap(a.size_, b.size_);
}

void CompleteBinaryTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

CompleteBinaryTree::Node* CompleteBinaryTree::nodeAt(std::size_t position) const {
    if (position == 0 || position > size_) return nullptr;
    std::size_t bit = 1;
    while (bit <= position) bit <<= 1U;
    bit >>= 2U;   
    Node* cur = root_;
    for (; bit > 0 && cur; bit >>= 1U) cur = (position & bit) ? cur->right : cur->left;
    return cur;
}

void CompleteBinaryTree::insert(const std::string& value) {
    Node* node = new Node{value, nullptr, nullptr};
    size_++;
    if (size_ == 1) {
        root_ = node;
        return;
    }
    Node* parent = nodeAt(size_ / 2);
    if (size_ % 2 == 0) parent->left = node;
    else parent->right = node;
}

CompleteBinaryTree::Node* CompleteBinaryTree::findNode(const std::string& value) const {
    if (!root_) return nullptr;
    std::deque<Node*> queue{root_};
    while (!queue.empty()) {
        Node* n = queue.front();
        queue.pop_front();
        if (n->value == value) return n;
        if (n->left) queue.push_back(n->left);
        if (n->right) queue.push_back(n->right);
    }
    return nullptr;
}

bool CompleteBinaryTree::remove(const std::string& value) {
    Node* target = findNode(value);
    if (!target) return false;
    Node* last = nodeAt(size_);
    if (size_ == 1) {
        delete root_;
        root_ = nullptr;
        size_ = 0;
        return true;
    }
    Node* parent = nodeAt(size_ / 2);
    target->value = std::move(last->value);
    if (parent->right == last) parent->right = nullptr;
    else parent->left = nullptr;
    delete last;
    size_--;
    return true;
}

bool CompleteBinaryTree::contains(const std::string& value) const {
    return findNode(value) != nullptr;
}

std::size_t CompleteBinaryTree::height() const {
    std::size_t h = 0;
    for (std::size_t n = size_; n > 0; n >>= 1U) h++;
    return h;
}

bool CompleteBinaryTree::isComplete() const {
    if (!root_) return true;
    std::deque<Node*> queue{root_};
    bool gapSeen = false;
    while (!queue.empty()) {
        Node* n = queue.front();
        queue.pop_front();
        for (Node* child : {n->left, n->right}) {
            if (!child) {
                gapSeen = true;
            } else {
                if (gapSeen) return false;
                queue.push_back(child);
            }
        }
    }
    return true;
}

std::vector<std::string> CompleteBinaryTree::levelOrder() const {
    // Обход в ширину на очереди из этой же библиотеки хранит номера узлов.
    std::vector<std::string> out;
    out.reserve(size_);
    if (!root_) return out;
    Queue queue;
    queue.push("1");
    while (!queue.empty()) {
        const std::size_t position = std::stoul(queue.pop());
        out.push_back(nodeAt(position)->value);
        if (2 * position <= size_) queue.push(std::to_string(2 * position));
        if (2 * position + 1 <= size_) queue.push(std::to_string(2 * position + 1));
    }
    return out;
}

void CompleteBinaryTree::preorderRec(const Node* node, std::vector<std::string>& out) {
    if (!node) return;
    out.push_back(node->value);
    preorderRec(node->left, out);
    preorderRec(node->right, out);
}

void CompleteBinaryTree::inorderRec(const Node* node, std::vector<std::string>& out) {
    if (!node) return;
    inorderRec(node->left, out);
    out.push_back(node->value);
    inorderRec(node->right, out);
}

void CompleteBinaryTree::postorderRec(const Node* node, std::vector<std::string>& out) {
    if (!node) return;
    postorderRec(node->left, out);
    postorderRec(node->right, out);
    out.push_back(node->value);
}

std::vector<std::string> CompleteBinaryTree::preorder() const {
    std::vector<std::string> out;
    preorderRec(root_, out);
    return out;
}

std::vector<std::string> CompleteBinaryTree::inorder() const {
    std::vector<std::string> out;
    inorderRec(root_, out);
    return out;
}

std::vector<std::string> CompleteBinaryTree::postorder() const {
    std::vector<std::string> out;
    postorderRec(root_, out);
    return out;
}

std::size_t CompleteBinaryTree::size() const {
    return size_;
}

void CompleteBinaryTree::clear() {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
}

std::vector<std::string> CompleteBinaryTree::toVector() const {
    return levelOrder();
}

std::string CompleteBinaryTree::typeName() const {
    return "complete_binary_tree";
}

void CompleteBinaryTree::fromVector(const std::vector<std::string>& items) {
    for (const std::string& item : items) insert(item);
}

}  // namespace ds
