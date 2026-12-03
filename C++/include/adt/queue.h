#pragma once

#include "sll.h"

template<class T>
class Queue {
public:
    void push(T value);
    T pop();
    const T& front() const;
    bool isEmpty() const noexcept;
    void clear() noexcept;
    void print(std::ostream& out = std::cout) const;

    void saveBinary(std::ostream& out) const;
    void loadBinary(std::istream& in);
    void saveText(std::ostream& out) const;
    void loadText(std::istream& in);

private:
    SinglyLinkedList<T> items_;
};

#include "queue.cpp"
