#include "tree.h"

#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>

using namespace std;

CompleteBinaryTree::CompleteBinaryTree(const CompleteBinaryTree& other)
    : root_(clone(other.root_.get())), size_(other.size_) {}

CompleteBinaryTree::CompleteBinaryTree(CompleteBinaryTree&& other) noexcept
    : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {}

CompleteBinaryTree& CompleteBinaryTree::operator=(CompleteBinaryTree other) noexcept {
    root_.swap(other.root_);
    std::swap(size_, other.size_);
    return *this;
}

void CompleteBinaryTree::insert(int value) {
    if (size_ == numeric_limits<size_t>::max()) {
        throw length_error("Tree capacity exceeded");
    }

    // Двоичная запись номера узла задаёт путь от корня.
    const size_t index = size_ + 1;
    size_t bit = 1;
    while (bit <= index / 2) bit <<= 1;

    auto* link = &root_;
    for (bit >>= 1; bit != 0; bit >>= 1) {
        link = index & bit ? &(*link)->right : &(*link)->left;
    }
    *link = std::make_unique<Node>(value);
    ++size_;
}

bool CompleteBinaryTree::contains(int value) const { return contains(root_.get(), value); }

bool CompleteBinaryTree::isEmpty() const noexcept { return !root_; }

size_t CompleteBinaryTree::size() const noexcept { return size_; }

void CompleteBinaryTree::clear() noexcept {
    root_.reset();
    size_ = 0;
}

bool CompleteBinaryTree::isComplete() const {
    bool gap = false;
    queue<const Node*> pending;
    pending.push(root_.get());
    while (!pending.empty()) {
        const auto* node = pending.front();
        pending.pop();
        if (!node) {
            gap = true;
        } else {
            if (gap) return false;
            pending.push(node->left.get());
            pending.push(node->right.get());
        }
    }
    return true;
}

vector<int> CompleteBinaryTree::getValuesBFS() const {
    vector<int> values;
    if (!root_) return values;

    values.reserve(size_);
    queue<const Node*> pending;
    pending.push(root_.get());
    while (!pending.empty()) {
        const auto* node = pending.front();
        pending.pop();
        values.push_back(node->value);
        if (node->left) pending.push(node->left.get());
        if (node->right) pending.push(node->right.get());
    }
    return values;
}

void CompleteBinaryTree::print(ostream& out) const {
    if (isEmpty()) {
        out << "Tree is empty\n";
        return;
    }
    out << "Tree (BFS): ";
    for (int value : getValuesBFS()) out << value << ' ';
    out << '\n';
}

CompleteBinaryTree::Node::Node(int item) : value(item) {}

unique_ptr<CompleteBinaryTree::Node> CompleteBinaryTree::clone(const Node* node) {
    if (!node) return nullptr;
    auto copy = std::make_unique<Node>(node->value);
    copy->left = clone(node->left.get());
    copy->right = clone(node->right.get());
    return copy;
}

bool CompleteBinaryTree::contains(const Node* node, int value) {
    return node && (node->value == value || contains(node->left.get(), value) ||
                    contains(node->right.get(), value));
}
