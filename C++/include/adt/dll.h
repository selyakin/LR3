#pragma once

#include <iostream>

template<class T>
class DoublyLinkedList {
public:
    struct Node {
        T value;
        Node* next = nullptr;
        Node* prev = nullptr;
    };
    DoublyLinkedList() = default;
    DoublyLinkedList(const DoublyLinkedList& other);
    DoublyLinkedList(DoublyLinkedList&& other) noexcept;
    DoublyLinkedList& operator=(DoublyLinkedList other) noexcept;
    ~DoublyLinkedList();
    void swap(DoublyLinkedList& other) noexcept;
    void addFront(T value);
    void addBack(T value);
    void addPost(Node* node, T value);
    void addPre(Node* node, T value);
    void removeFront() noexcept;
    void removeBack() noexcept;
    void removePost(Node* node) noexcept;
    void removePre(Node* node) noexcept;
    void removeByValue(const T& value);
    Node* find(const T& value);
    const Node* find(const T& value) const;
    Node* getHead() noexcept;
    const Node* getHead() const noexcept;
    Node* getTail() noexcept;
    const Node* getTail() const noexcept;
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

    template<class U>
    void insertBetween(Node* prev, Node* next, U&& value);
    void erase(Node* node) noexcept;
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
};

#include "dll.cpp"
