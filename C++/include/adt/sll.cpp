#include "binary_format.h"
#include "text_format.h"

#include <memory>
#include <utility>

template<class T>
SinglyLinkedList<T>::SinglyLinkedList(const SinglyLinkedList& other)
    : SinglyLinkedList() {
    for (const Node* node = other.head_; node; node = node->next) addBack(node->value);
}

template<class T>
SinglyLinkedList<T>::SinglyLinkedList(SinglyLinkedList&& other) noexcept { swap(other); }

template<class T>
SinglyLinkedList<T>& SinglyLinkedList<T>::operator=(SinglyLinkedList other) noexcept {
    swap(other);
    return *this;
}

template<class T>
SinglyLinkedList<T>::~SinglyLinkedList() { clear(); }

template<class T>
void SinglyLinkedList<T>::swap(SinglyLinkedList& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
}

template<class T>
void SinglyLinkedList<T>::addFront(T value) {
    auto* node = new Node{std::move_if_noexcept(value), head_};
    if (!tail_) tail_ = node;
    head_ = node;
}

template<class T>
void SinglyLinkedList<T>::addBack(T value) {
    if (tail_) addPost(tail_, std::move_if_noexcept(value));
    else addFront(std::move_if_noexcept(value));
}

template<class T>
void SinglyLinkedList<T>::addPost(Node* node, T value) {
    if (!node) return;
    node->next = new Node{std::move_if_noexcept(value), node->next};
    if (node == tail_) tail_ = node->next;
}

template<class T>
void SinglyLinkedList<T>::addPre(const Node* node, T value) {
    if (!node) return;
    if (node == head_) addFront(std::move_if_noexcept(value));
    else addPost(predecessor(node), std::move_if_noexcept(value));
}

template<class T>
void SinglyLinkedList<T>::removeFront() noexcept {
    if (!head_) return;
    Node* victim = head_;
    head_ = head_->next;
    if (!head_) tail_ = nullptr;
    delete victim;
}

template<class T>
void SinglyLinkedList<T>::removeBack() noexcept {
    if (head_ == tail_) removeFront();
    else removePost(predecessor(tail_));
}

template<class T>
void SinglyLinkedList<T>::removePost(Node* node) noexcept {
    if (!node || !node->next) return;
    Node* victim = node->next;
    node->next = victim->next;
    if (victim == tail_) tail_ = node;
    delete victim;
}

template<class T>
void SinglyLinkedList<T>::removePre(const Node* node) noexcept {
    if (!node) return;
    const Node* previous = predecessor(node);
    if (!previous) return;
    if (previous == head_) removeFront();
    else removePost(predecessor(previous));
}

template<class T>
void SinglyLinkedList<T>::removeByValue(const T& value) {
    // Удаляемый узел может хранить само значение, с которым идёт сравнение.
    std::unique_ptr<Node> referenced;
    Node* previous = nullptr;
    Node** link = &head_;
    while (Node* node = *link) {
        if (node->value == value) {
            *link = node->next;
            if (node == tail_) tail_ = previous;
            if (std::addressof(node->value) == std::addressof(value)) referenced.reset(node);
            else delete node;
        } else {
            previous = node;
            link = &node->next;
        }
    }
}

template<class T>
typename SinglyLinkedList<T>::Node* SinglyLinkedList<T>::find(const T& value) {
    return const_cast<Node*>(std::as_const(*this).find(value));
}

template<class T>
const typename SinglyLinkedList<T>::Node* SinglyLinkedList<T>::find(const T& value) const {
    for (const Node* node = head_; node; node = node->next) {
        if (node->value == value) return node;
    }
    return nullptr;
}

template<class T>
typename SinglyLinkedList<T>::Node* SinglyLinkedList<T>::getHead() noexcept { return head_; }

template<class T>
const typename SinglyLinkedList<T>::Node* SinglyLinkedList<T>::getHead() const noexcept { return head_; }

template<class T>
bool SinglyLinkedList<T>::contain(const T& value) const { return find(value) != nullptr; }

template<class T>
bool SinglyLinkedList<T>::isEmpty() const noexcept { return !head_; }

template<class T>
void SinglyLinkedList<T>::clear() noexcept {
    while (head_) removeFront();
}

template<class T>
void SinglyLinkedList<T>::print(std::ostream& out) const {
    out << "SLL: ";
    for (const Node* node = head_; node; node = node->next) out << node->value << ' ';
    out << '\n';
}

template<class T>
typename SinglyLinkedList<T>::Node* SinglyLinkedList<T>::predecessor(const Node* target) noexcept {
    Node* node = head_;
    while (node && node->next != target) node = node->next;
    return node;
}

template<class T>
void SinglyLinkedList<T>::saveBinary(std::ostream& out) const {
    this->template saveRecord<BinaryFormat>(out);
}

template<class T>
void SinglyLinkedList<T>::loadBinary(std::istream& in) {
    this->template loadRecord<BinaryFormat>(in);
}

template<class T>
void SinglyLinkedList<T>::saveText(std::ostream& out) const {
    this->template saveRecord<TextFormat>(out);
}

template<class T>
void SinglyLinkedList<T>::loadText(std::istream& in) {
    this->template loadRecord<TextFormat>(in);
}

template<class T>
template<class Format>
void SinglyLinkedList<T>::saveRecord(std::ostream& out) const {
    std::size_t count = 0;
    for (const auto* node = getHead(); node; node = node->next) ++count;
    Format::template writeRecordHeader<T>(out, BinaryKind::SinglyLinkedList, count);
    for (const auto* node = getHead(); node; node = node->next) Format::writeValue(out, node->value);
}

template<class T>
template<class Format>
void SinglyLinkedList<T>::loadRecord(std::istream& in) {
    const auto count = Format::template readRecordHeader<T>(in, BinaryKind::SinglyLinkedList);
    SinglyLinkedList restored;
    for (std::uint32_t i = 0; i < count; ++i) restored.addBack(Format::template readValue<T>(in));
    swap(restored);
}
