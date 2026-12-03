#pragma once

#include "sll.h"

#include <vector>

template<class T>
class Stack {
public:
    void push(T value);
    T pop();
    const T& top() const;
    bool isEmpty() const noexcept;
    void clear() noexcept;
    void print(std::ostream& out = std::cout) const;

    void saveBinary(std::ostream& out) const;
    void loadBinary(std::istream& in);
    void saveText(std::ostream& out) const;
    void loadText(std::istream& in);

private:
    std::vector<const T*> valuesTopFirst() const;

    SinglyLinkedList<T> items_;
};

#include "stack.cpp"
