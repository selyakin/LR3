#pragma once

#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

class CompleteBinaryTree {
public:
    CompleteBinaryTree() = default;
    CompleteBinaryTree(const CompleteBinaryTree& other);
    CompleteBinaryTree(CompleteBinaryTree&& other) noexcept;
    CompleteBinaryTree& operator=(CompleteBinaryTree other) noexcept;
    void insert(int value);
    bool contains(int value) const;
    bool isEmpty() const noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;
    bool isComplete() const;
    std::vector<int> getValuesBFS() const;
    void print(std::ostream& out = std::cout) const;

    void saveBinary(std::ostream& out) const;
    void loadBinary(std::istream& in);
    void saveText(std::ostream& out) const;
    void loadText(std::istream& in);

private:
    struct Node {
        explicit Node(int item);
        int value;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
    };
    static std::unique_ptr<Node> clone(const Node* node);
    static bool contains(const Node* node, int value);
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
};
