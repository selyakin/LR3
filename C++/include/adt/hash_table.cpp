#include "binary_format.h"
#include "text_format.h"

#include <limits>
#include <stdexcept>
#include <utility>

template<class Key, class Value, class Hash, class Equal>
HashTable<Key, Value, Hash, Equal>::HashTable(Hash hash, Equal equal)
    : buckets_(std::make_unique<Node*[]>(capacity_)), hash_(std::move(hash)), equal_(std::move(equal)) {}

template<class Key, class Value, class Hash, class Equal>
HashTable<Key, Value, Hash, Equal>::~HashTable() {
    for (std::size_t i = 0; i < capacity_; ++i) {
        auto* node = buckets_[i];
        while (node) {
            auto* next = node->next;
            delete node;
            node = next;
        }
    }
}

template<class Key, class Value, class Hash, class Equal>
bool HashTable<Key, Value, Hash, Equal>::put(Key key, Value value) {
    const auto hash = hash_(key);
    if (auto* node = lookup(key, hash)) {
        node->value = std::move(value);
        return false;
    }
    if (size_ == capacity()) grow();

    auto& head = buckets_[hash % capacity()];
    head = new Node{std::move_if_noexcept(key), std::move_if_noexcept(value), hash, head};
    ++size_;
    return true;
}

template<class Key, class Value, class Hash, class Equal>
const Value* HashTable<Key, Value, Hash, Equal>::find(const Key& key) const {
    const auto* node = lookup(key, hash_(key));
    return node ? &node->value : nullptr;
}

template<class Key, class Value, class Hash, class Equal>
bool HashTable<Key, Value, Hash, Equal>::remove(const Key& key) {
    const auto hash = hash_(key);
    auto** link = &buckets_[hash % capacity()];
    while (*link) {
        auto* node = *link;
        if (node->hash == hash && equal_(node->key, key)) {
            *link = node->next;
            delete node;
            --size_;
            return true;
        }
        link = &node->next;
    }
    return false;
}

template<class Key, class Value, class Hash, class Equal>
std::size_t HashTable<Key, Value, Hash, Equal>::size() const noexcept { return size_; }

template<class Key, class Value, class Hash, class Equal>
std::size_t HashTable<Key, Value, Hash, Equal>::capacity() const noexcept { return capacity_; }

template<class Key, class Value, class Hash, class Equal>
typename HashTable<Key, Value, Hash, Equal>::Node*
HashTable<Key, Value, Hash, Equal>::lookup(const Key& key, std::size_t hash) const {
    for (auto* node = buckets_[hash % capacity()]; node; node = node->next) {
        if (node->hash == hash && equal_(node->key, key)) return node;
    }
    return nullptr;
}

template<class Key, class Value, class Hash, class Equal>
void HashTable<Key, Value, Hash, Equal>::grow() {
    if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
        throw std::length_error("HashTable capacity overflow");
    }

    const auto nextCapacity = capacity_ * 2;
    auto next = std::make_unique<Node*[]>(nextCapacity);
    for (std::size_t i = 0; i < capacity_; ++i) {
        auto* node = buckets_[i];
        while (node) {
            auto* successor = node->next;
            auto& head = next[node->hash % nextCapacity];
            node->next = head;
            head = node;
            node = successor;
        }
    }
    buckets_.swap(next);
    capacity_ = nextCapacity;
}

template<class Key, class Value, class Hash, class Equal>
void HashTable<Key, Value, Hash, Equal>::saveBinary(std::ostream& out) const {
    this->template saveRecord<BinaryFormat>(out);
}

template<class Key, class Value, class Hash, class Equal>
void HashTable<Key, Value, Hash, Equal>::loadBinary(std::istream& in) {
    this->template loadRecord<BinaryFormat>(in);
}

template<class Key, class Value, class Hash, class Equal>
void HashTable<Key, Value, Hash, Equal>::saveText(std::ostream& out) const {
    this->template saveRecord<TextFormat>(out);
}

template<class Key, class Value, class Hash, class Equal>
void HashTable<Key, Value, Hash, Equal>::loadText(std::istream& in) {
    this->template loadRecord<TextFormat>(in);
}

template<class Key, class Value, class Hash, class Equal>
template<class Format>
void HashTable<Key, Value, Hash, Equal>::saveRecord(std::ostream& out) const {
    Format::template writeRecordHeader<Key, Value>(out, BinaryKind::HashTable, size());
    for (std::size_t i = 0; i < capacity_; ++i) {
        for (const Node* node = buckets_[i]; node; node = node->next) {
            Format::writeValue(out, node->key);
            Format::writeValue(out, node->value);
        }
    }
}

template<class Key, class Value, class Hash, class Equal>
template<class Format>
void HashTable<Key, Value, Hash, Equal>::loadRecord(std::istream& in) {
    const auto count = Format::template readRecordHeader<Key, Value>(in, BinaryKind::HashTable);
    HashTable restored(hash_, equal_);
    for (std::uint32_t i = 0; i < count; ++i) {
        auto key = Format::template readValue<Key>(in);
        auto value = Format::template readValue<Value>(in);
        if (!restored.put(std::move(key), std::move(value))) {
            throw std::runtime_error("Duplicate key in binary hash table");
        }
    }
    buckets_.swap(restored.buckets_);
    std::swap(capacity_, restored.capacity_);
    std::swap(size_, restored.size_);
}
