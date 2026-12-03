#include "binary_format.h"
#include "text_format.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

template<class T>
Array<T>::Array(std::size_t count)
    : Array() {
    reserve(count);
    if (count != 0) std::uninitialized_value_construct_n(data_, count);
    size_ = count;
}

template<class T>
Array<T>::Array(std::initializer_list<T> items)
    : Array() {
    reserve(items.size());
    if (items.size() != 0) {
        std::uninitialized_copy(items.begin(), items.end(), data_);
    }
    size_ = items.size();
}

template<class T>
Array<T>::Array(const Array& other)
    : Array() {
    reserve(other.size_);
    if (other.size_ != 0) {
        std::uninitialized_copy_n(other.data_, other.size_, data_);
    }
    size_ = other.size_;
}

template<class T>
Array<T>::Array(Array&& other) noexcept { swap(other); }

template<class T>
Array<T>& Array<T>::operator=(Array other) noexcept {
    swap(other);
    return *this;
}

template<class T>
Array<T>::~Array() {
    if (data_) {
        std::destroy_n(data_, size_);
        allocator_.deallocate(data_, capacity_);
    }
}

template<class T>
void Array<T>::swap(Array& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

template<class T>
void Array<T>::reserve(std::size_t count) {
    if (count <= capacity_) return;

    Array next;
    next.data_ = next.allocator_.allocate(count);
    next.capacity_ = count;
    for (std::size_t i = 0; i < size_; ++i) {
        next.append(std::move_if_noexcept(data_[i]));
    }
    swap(next);
}

template<class T>
void Array<T>::push(T value) {
    ensureSpace();
    append(std::move_if_noexcept(value));
}

template<class T>
void Array<T>::insert(std::size_t index, T value) {
    if (index > size_) throw std::out_of_range("Array::insert");
    if (index == size_) {
        push(std::move_if_noexcept(value));
        return;
    }
    ensureSpace();
    append(std::move_if_noexcept(data_[size_ - 1]));
    try {
        std::move_backward(data_ + index, data_ + size_ - 2, data_ + size_ - 1);
        data_[index] = std::move(value);
    } catch (...) {
        std::destroy_at(data_ + --size_);
        throw;
    }
}

template<class T>
T& Array<T>::get(std::size_t index) {
    if (index >= size_) throw std::out_of_range("Array::get");
    return data_[index];
}

template<class T>
const T& Array<T>::get(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("Array::get");
    return data_[index];
}

template<class T>
void Array<T>::remove(std::size_t index) {
    if (index >= size_) throw std::out_of_range("Array::remove");
    std::move(data_ + index + 1, end(), data_ + index);
    std::destroy_at(data_ + --size_);
}

template<class T>
void Array<T>::replace(std::size_t index, T value) { get(index) = std::move(value); }

template<class T>
std::size_t Array<T>::size() const noexcept { return size_; }

template<class T>
T* Array<T>::begin() noexcept { return data_; }

template<class T>
const T* Array<T>::begin() const noexcept { return data_; }

template<class T>
T* Array<T>::end() noexcept { return size_ == 0 ? data_ : data_ + size_; }

template<class T>
const T* Array<T>::end() const noexcept { return size_ == 0 ? data_ : data_ + size_; }

template<class T>
void Array<T>::print(std::ostream& out) const {
    out << "Array: \n";
    for (std::size_t i = 0; i < size_; ++i) {
        out << "array[" << i << "] = " << data_[i] << '\n';
    }
}

template<class T>
template<class U>
void Array<T>::append(U&& value) {
    std::allocator_traits<std::allocator<T>>::construct(
        allocator_, data_ + size_, std::forward<U>(value));
    ++size_;
}

template<class T>
void Array<T>::ensureSpace() {
    if (size_ != capacity_) return;
    const auto limit = std::allocator_traits<std::allocator<T>>::max_size(allocator_);
    if (size_ == limit) throw std::length_error("Array capacity exceeded");
    reserve(capacity_ == 0 ? 1 : capacity_ + std::min(capacity_, limit - capacity_));
}

template<class T>
void Array<T>::saveBinary(std::ostream& out) const {
    this->template saveRecord<BinaryFormat>(out);
}

template<class T>
void Array<T>::loadBinary(std::istream& in) {
    this->template loadRecord<BinaryFormat>(in);
}

template<class T>
void Array<T>::saveText(std::ostream& out) const {
    this->template saveRecord<TextFormat>(out);
}

template<class T>
void Array<T>::loadText(std::istream& in) {
    this->template loadRecord<TextFormat>(in);
}

template<class T>
template<class Format>
void Array<T>::saveRecord(std::ostream& out) const {
    Format::template writeRecordHeader<T>(out, BinaryKind::Array, size());
    for (const auto& value : *this) Format::writeValue(out, value);
}

template<class T>
template<class Format>
void Array<T>::loadRecord(std::istream& in) {
    const auto count = Format::template readRecordHeader<T>(in, BinaryKind::Array);
    Array restored;
    for (std::uint32_t i = 0; i < count; ++i) restored.push(Format::template readValue<T>(in));
    swap(restored);
}
