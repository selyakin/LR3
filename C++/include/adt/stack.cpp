#include "binary_format.h"
#include "text_format.h"
#include <vector>

#include <stdexcept>
#include <utility>

template<class T>
void Stack<T>::push(T value) { items_.addFront(std::move_if_noexcept(value)); }

template<class T>
T Stack<T>::pop() {
    if (isEmpty()) throw std::out_of_range("Stack::pop: empty stack");
    T value(std::move_if_noexcept(items_.getHead()->value));
    items_.removeFront();
    return value;
}

template<class T>
const T& Stack<T>::top() const {
    if (isEmpty()) throw std::out_of_range("Stack::top: empty stack");
    return items_.getHead()->value;
}

template<class T>
bool Stack<T>::isEmpty() const noexcept { return items_.isEmpty(); }

template<class T>
void Stack<T>::clear() noexcept { items_.clear(); }

template<class T>
void Stack<T>::print(std::ostream& out) const {
    out << "Stack: ";
    for (const auto* node = items_.getHead(); node; node = node->next) out << node->value << ' ';
    out << '\n';
}

template<class T>
std::vector<const T*> Stack<T>::valuesTopFirst() const {
    std::vector<const T*> values;
    for (const auto* node = items_.getHead(); node; node = node->next) values.push_back(&node->value);
    return values;
}

template<class T>
void Stack<T>::saveBinary(std::ostream& out) const {
    const auto values = valuesTopFirst();
    BinaryFormat::writeRecordHeader<T>(out, BinaryKind::Stack, values.size());
    for (auto it = values.rbegin(); it != values.rend(); ++it) BinaryFormat::writeValue(out, **it);
}

template<class T>
void Stack<T>::loadBinary(std::istream& in) {
    const auto count = BinaryFormat::readRecordHeader<T>(in, BinaryKind::Stack);
    Stack restored;
    for (std::uint32_t i = 0; i < count; ++i) restored.push(BinaryFormat::readValue<T>(in));
    items_.swap(restored.items_);
}

template<class T>
void Stack<T>::saveText(std::ostream& out) const {
    const auto values = valuesTopFirst();
    TextFormat::writeRecordHeader<T>(out, BinaryKind::Stack, values.size());
    for (auto it = values.rbegin(); it != values.rend(); ++it) TextFormat::writeValue(out, **it);
}

template<class T>
void Stack<T>::loadText(std::istream& in) {
    const auto count = TextFormat::readRecordHeader<T>(in, BinaryKind::Stack);
    Stack restored;
    for (std::uint32_t i = 0; i < count; ++i) restored.push(TextFormat::readValue<T>(in));
    items_.swap(restored.items_);
}
