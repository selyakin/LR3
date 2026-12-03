#include "binary_format.h"
#include "text_format.h"

#include <stdexcept>
#include <utility>

template<class T>
void Queue<T>::push(T value) { items_.addBack(std::move_if_noexcept(value)); }

template<class T>
T Queue<T>::pop() {
    if (isEmpty()) throw std::out_of_range("Queue::pop: empty queue");
    T value(std::move_if_noexcept(items_.getHead()->value));
    items_.removeFront();
    return value;
}

template<class T>
const T& Queue<T>::front() const {
    if (isEmpty()) throw std::out_of_range("Queue::front: empty queue");
    return items_.getHead()->value;
}

template<class T>
bool Queue<T>::isEmpty() const noexcept { return items_.isEmpty(); }

template<class T>
void Queue<T>::clear() noexcept { items_.clear(); }

template<class T>
void Queue<T>::print(std::ostream& out) const {
    out << "Queue: ";
    for (const auto* node = items_.getHead(); node; node = node->next) out << node->value << ' ';
    out << '\n';
}

template<class T>
void Queue<T>::saveBinary(std::ostream& out) const {
    std::size_t count = 0;
    for (const auto* node = items_.getHead(); node; node = node->next) ++count;
    BinaryFormat::writeRecordHeader<T>(out, BinaryKind::Queue, count);
    for (const auto* node = items_.getHead(); node; node = node->next) BinaryFormat::writeValue(out, node->value);
}

template<class T>
void Queue<T>::loadBinary(std::istream& in) {
    const auto count = BinaryFormat::readRecordHeader<T>(in, BinaryKind::Queue);
    Queue restored;
    for (std::uint32_t i = 0; i < count; ++i) restored.push(BinaryFormat::readValue<T>(in));
    items_.swap(restored.items_);
}

template<class T>
void Queue<T>::saveText(std::ostream& out) const {
    std::size_t count = 0;
    for (const auto* node = items_.getHead(); node; node = node->next) ++count;
    TextFormat::writeRecordHeader<T>(out, BinaryKind::Queue, count);
    for (const auto* node = items_.getHead(); node; node = node->next) TextFormat::writeValue(out, node->value);
}

template<class T>
void Queue<T>::loadText(std::istream& in) {
    const auto count = TextFormat::readRecordHeader<T>(in, BinaryKind::Queue);
    Queue restored;
    for (std::uint32_t i = 0; i < count; ++i) restored.push(TextFormat::readValue<T>(in));
    items_.swap(restored.items_);
}
