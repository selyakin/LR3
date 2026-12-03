#pragma once

#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <memory>

template<class T>
class Array {
public:
    Array() = default;
    explicit Array(std::size_t count);
    Array(std::initializer_list<T> items);
    Array(const Array& other);
    Array(Array&& other) noexcept;
    Array& operator=(Array other) noexcept;
    ~Array();
    void swap(Array& other) noexcept;
    void reserve(std::size_t count);
    void push(T value);
    void insert(std::size_t index, T value);
    T& get(std::size_t index);
    const T& get(std::size_t index) const;
    void remove(std::size_t index);
    void replace(std::size_t index, T value);
    std::size_t size() const noexcept;
    T* begin() noexcept;
    const T* begin() const noexcept;
    T* end() noexcept;
    const T* end() const noexcept;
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
    void append(U&& value);
    void ensureSpace();
    std::allocator<T> allocator_;
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};

#include "array.cpp"
