#include "binary_format.h"
#include "text_format.h"

#include <memory>
#include <utility>

template<class T>
DoublyLinkedList<T>::DoublyLinkedList(const DoublyLinkedList& other)
    : DoublyLinkedList() {
    for (const Node* node = other.head_; node; node = node->next) addBack(node->value);
}

template<class T>
DoublyLinkedList<T>::DoublyLinkedList(DoublyLinkedList&& other) noexcept { swap(other); }

template<class T>
DoublyLinkedList<T>& DoublyLinkedList<T>::operator=(DoublyLinkedList other) noexcept {
    swap(other);
    return *this;
}

template<class T>
DoublyLinkedList<T>::~DoublyLinkedList() { clear(); }

template<class T>
void DoublyLinkedList<T>::swap(DoublyLinkedList& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
}

template<class T>
void DoublyLinkedList<T>::addFront(T value) { insertBetween(nullptr, head_, std::move_if_noexcept(value)); }

template<class T>
void DoublyLinkedList<T>::addBack(T value) { insertBetween(tail_, nullptr, std::move_if_noexcept(value)); }

template<class T>
void DoublyLinkedList<T>::addPost(Node* node, T value) {
    if (node) insertBetween(node, node->next, std::move_if_noexcept(value));
}

template<class T>
void DoublyLinkedList<T>::addPre(Node* node, T value) {
    if (node) insertBetween(node->prev, node, std::move_if_noexcept(value));
}

template<class T>
void DoublyLinkedList<T>::removeFront() noexcept { erase(head_); }

template<class T>
void DoublyLinkedList<T>::removeBack() noexcept { erase(tail_); }

template<class T>
void DoublyLinkedList<T>::removePost(Node* node) noexcept { if (node) erase(node->next); }

template<class T>
void DoublyLinkedList<T>::removePre(Node* node) noexcept { if (node) erase(node->prev); }

template<class T>
void DoublyLinkedList<T>::removeByValue(const T& value) {
    // Откладываем удаление узла, если переданное значение принадлежит ему.
    Node* referenced = nullptr;
    for (Node* node = head_; node;) {
        Node* next = node->next;
        if (node->value == value) {
            if (std::addressof(node->value) == std::addressof(value)) referenced = node;
            else erase(node);
        }
        node = next;
    }
    erase(referenced);
}

template<class T>
typename DoublyLinkedList<T>::Node* DoublyLinkedList<T>::find(const T& value) {
    return const_cast<Node*>(std::as_const(*this).find(value));
}

template<class T>
const typename DoublyLinkedList<T>::Node* DoublyLinkedList<T>::find(const T& value) const {
    for (const Node* node = head_; node; node = node->next) {
        if (node->value == value) return node;
    }
    return nullptr;
}

template<class T>
typename DoublyLinkedList<T>::Node* DoublyLinkedList<T>::getHead() noexcept { return head_; }

template<class T>
const typename DoublyLinkedList<T>::Node* DoublyLinkedList<T>::getHead() const noexcept { return head_; }

template<class T>
typename DoublyLinkedList<T>::Node* DoublyLinkedList<T>::getTail() noexcept { return tail_; }

template<class T>
const typename DoublyLinkedList<T>::Node* DoublyLinkedList<T>::getTail() const noexcept { return tail_; }

template<class T>
bool DoublyLinkedList<T>::contain(const T& value) const { return find(value) != nullptr; }

template<class T>
bool DoublyLinkedList<T>::isEmpty() const noexcept { return !head_; }

template<class T>
void DoublyLinkedList<T>::clear() noexcept {
    while (head_) removeFront();
}

template<class T>
void DoublyLinkedList<T>::print(std::ostream& out) const {
    out << "DLL: ";
    for (const Node* node = head_; node; node = node->next) out << node->value << ' ';
    out << '\n';
}

template<class T>
template<class U>
void DoublyLinkedList<T>::insertBetween(Node* prev, Node* next, U&& value) {
    Node* node = new Node{std::forward<U>(value), next, prev};
    if (prev) prev->next = node;
    else head_ = node;
    if (next) next->prev = node;
    else tail_ = node;
}

template<class T>
void DoublyLinkedList<T>::erase(Node* node) noexcept {
    if (!node) return;
    if (node->prev) node->prev->next = node->next;
    else head_ = node->next;
    if (node->next) node->next->prev = node->prev;
    else tail_ = node->prev;
    delete node;
}

template<class T>
void DoublyLinkedList<T>::saveBinary(std::ostream& out) const {
    this->template saveRecord<BinaryFormat>(out);
}

template<class T>
void DoublyLinkedList<T>::loadBinary(std::istream& in) {
    this->template loadRecord<BinaryFormat>(in);
}

template<class T>
void DoublyLinkedList<T>::saveText(std::ostream& out) const {
    this->template saveRecord<TextFormat>(out);
}

template<class T>
void DoublyLinkedList<T>::loadText(std::istream& in) {
    this->template loadRecord<TextFormat>(in);
}

template<class T>
template<class Format>
void DoublyLinkedList<T>::saveRecord(std::ostream& out) const {
    std::size_t count = 0;
    for (const auto* node = getHead(); node; node = node->next) ++count;
    Format::template writeRecordHeader<T>(out, BinaryKind::DoublyLinkedList, count);
    for (const auto* node = getHead(); node; node = node->next) Format::writeValue(out, node->value);
}

template<class T>
template<class Format>
void DoublyLinkedList<T>::loadRecord(std::istream& in) {
    const auto count = Format::template readRecordHeader<T>(in, BinaryKind::DoublyLinkedList);
    DoublyLinkedList restored;
    for (std::uint32_t i = 0; i < count; ++i) restored.addBack(Format::template readValue<T>(in));
    swap(restored);
}
