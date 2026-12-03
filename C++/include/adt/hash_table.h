#pragma once

#include <cstddef>
#include <functional>
#include <iosfwd>
#include <memory>
#include <string>

template<class Key = std::string, class Value = std::string,
         class Hash = std::hash<Key>,
         class Equal = std::equal_to<Key>>
class HashTable {
public:
    explicit HashTable(Hash hash = Hash{}, Equal equal = Equal{});
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    ~HashTable();
    bool put(Key key, Value value);
    const Value* find(const Key& key) const;
    bool remove(const Key& key);
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;

    void saveBinary(std::ostream& out) const;
    void loadBinary(std::istream& in);
    void saveText(std::ostream& out) const;
    void loadText(std::istream& in);

private:
    template<class Format>
    void saveRecord(std::ostream& out) const;
    template<class Format>
    void loadRecord(std::istream& in);

    struct Node {
        Key key{};
        Value value{};
        std::size_t hash = 0;
        Node* next = nullptr;
    };
    Node* lookup(const Key& key, std::size_t hash) const;
    void grow();
    std::size_t capacity_ = 8;
    std::unique_ptr<Node*[]> buckets_;
    Hash hash_;
    Equal equal_;
    std::size_t size_ = 0;
};

#include "hash_table.cpp"
