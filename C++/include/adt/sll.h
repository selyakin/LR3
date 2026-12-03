#pragma once

#include <iostream>

template<class T>
class SinglyLinkedList {
public:
    struct Node {
        T value;
        Node* next = nullptr;
    };
    SinglyLinkedList() = default;
    SinglyLinkedList(const SinglyLinkedList& other);
    SinglyLinkedList(SinglyLinkedList&& other) noexcept;
    SinglyLinkedList& operator=(SinglyLinkedList other) noexcept;
    ~SinglyLinkedList();
    void swap(SinglyLinkedList& other) noexcept;
    void addFront(T value);
    void addBack(T value);
    void addPost(Node* node, T value);
    void addPre(const Node* node, T value);
    void removeFront() noexcept;
    void removeBack() noexcept;
    void removePost(Node* node) noexcept;
    void removePre(const Node* node) noexcept;
    void removeByValue(const T& value);
    Node* find(const T& value);
    const Node* find(const T& value) const;
    Node* getHead() noexcept;
    const Node* getHead() const noexcept;
    bool contain(const T& value) const;
    bool isEmpty() const noexcept;
    void clear() noexcept;
    void print(std::ostream& out = std::cout) const;

    void saveBinary(std::ostream& out) const;
    void loadBinary(std::istream& in);
    void saveText(std::ostream& out) const;
    void loadText(std::istream& in);

private:
    template<class Format>
    void saveRecord(std::ostream& out) const;
    template<class Format>
    void loadRecord(std::istream& in);

    Node* predecessor(const Node* target) noexcept;
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
};

#include "sll.cpp"
