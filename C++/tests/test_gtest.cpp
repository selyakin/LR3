#include "adt/array.h"
#include "adt/dll.h"
#include "adt/hash_table.h"
#include "adt/queue.h"
#include "adt/sll.h"
#include "adt/stack.h"
#include "adt/tree.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

static vector<string> forwardValues(const SinglyLinkedList<string>& list) {
    vector<string> values;
    for (auto node = list.getHead(); node; node = node->next) values.push_back(node->value);
    return values;
}

static vector<string> forwardValues(const DoublyLinkedList<string>& list) {
    vector<string> values;
    for (auto node = list.getHead(); node; node = node->next) values.push_back(node->value);
    return values;
}

TEST(ArrayTest, InsertsRemovesAndReplacesAcrossCapacityChanges) {
    Array<string> array;
    array.push("10");
    array.push(array.get(0));
    array.insert(1, "20");
    array.insert(array.size(), "30");
    array.remove(2);
    array.replace(0, "40");
    array.reserve(100);
    array.reserve(10);

    ASSERT_EQ(array.size(), 3u);
    EXPECT_EQ(array.get(0), "40");
    EXPECT_EQ(array.get(1), "20");
    EXPECT_EQ(array.get(2), "30");
}

TEST(ArrayTest, CopiesMovesAndProvidesConstAndMutableIterators) {
    Array<string> emptyStrings(2);
    EXPECT_EQ(emptyStrings.get(0), "");
    EXPECT_EQ(emptyStrings.get(1), "");

    Array<string> original{"3", "1", "2"};
    std::sort(original.begin(), original.end());
    const Array<string> copy = original;
    EXPECT_EQ(vector<string>(copy.begin(), copy.end()), (vector<string>{"1", "2", "3"}));
    EXPECT_EQ(copy.get(1), "2");

    emptyStrings = std::move(original);
    EXPECT_EQ(original.size(), 0u);
    EXPECT_EQ(emptyStrings.size(), 3u);
    emptyStrings.replace(0, "9");
    EXPECT_EQ(copy.get(0), "1");
}

TEST(ArrayTest, RejectsInvalidIndexesAndPrintsContents) {
    Array<string> array;
    EXPECT_EQ(array.begin(), array.end());
    EXPECT_EQ(std::as_const(array).begin(), std::as_const(array).end());
    EXPECT_THROW(array.insert(1, "x"), out_of_range);
    EXPECT_THROW(array.get(0), out_of_range);
    EXPECT_THROW(std::as_const(array).get(0), out_of_range);
    EXPECT_THROW(array.remove(0), out_of_range);
    EXPECT_THROW(array.replace(0, "x"), out_of_range);

    array.push("one");
    ostringstream text;
    array.print(text);
    EXPECT_EQ(text.str(), "Array: \narray[0] = one\n");
}

TEST(ArrayTest, AcceptsAnAliasedValueDuringInsertion) {
    Array<string> array{"first", "second"};
    array.insert(0, array.get(1));
    ASSERT_EQ(array.size(), 3u);
    EXPECT_EQ(array.get(0), "second");
    EXPECT_EQ(array.get(1), "first");
    EXPECT_EQ(array.get(2), "second");
}

TEST(SinglyLinkedListTest, InsertsAndRemovesAroundNodes) {
    SinglyLinkedList<string> list;
    list.addBack("2");
    list.addPre(list.getHead(), "1");
    list.addPost(list.find("2"), "4");
    list.addPre(list.find("4"), "3");
    EXPECT_EQ(forwardValues(list), (vector<string>{"1", "2", "3", "4"}));

    list.removePre(list.find("4"));
    list.removePre(list.find("2"));
    list.removePost(list.find("2"));
    ASSERT_EQ(forwardValues(list), (vector<string>{"2"}));
    list.removePre(list.getHead());
    list.removePost(list.getHead());
    list.removeBack();
    EXPECT_TRUE(list.isEmpty());
    list.addBack("5");
    EXPECT_EQ(forwardValues(list), (vector<string>{"5"}));
}

TEST(SinglyLinkedListTest, RemovesRepeatedValuesAndOwnsItsCopies) {
    SinglyLinkedList<string> list;
    list.removeFront();
    list.removeBack();
    list.addPost(nullptr, "1");
    list.addPre(nullptr, "1");
    list.removePost(nullptr);
    list.removePre(nullptr);
    EXPECT_TRUE(list.isEmpty());

    for (const char* value : {"1", "1", "2", "1", "3", "1"}) list.addBack(value);
    list.removeByValue(list.getHead()->value);
    list.removeByValue("7");
    EXPECT_FALSE(list.contain("1"));
    EXPECT_TRUE(list.contain("2"));
    EXPECT_EQ(forwardValues(list), (vector<string>{"2", "3"}));

    SinglyLinkedList<string> copy = list;
    copy.removeBack();
    EXPECT_EQ(forwardValues(copy), (vector<string>{"2"}));
    EXPECT_EQ(forwardValues(list), (vector<string>{"2", "3"}));
    copy = std::move(list);
    EXPECT_TRUE(list.isEmpty());
    ostringstream text;
    copy.print(text);
    EXPECT_EQ(text.str(), "SLL: 2 3 \n");
    copy.clear();
    EXPECT_TRUE(copy.isEmpty());
}

TEST(DoublyLinkedListTest, PreservesLinksWhenEditingAtBothEndsAndInTheMiddle) {
    DoublyLinkedList<string> list;
    list.addFront("2");
    list.addPre(list.getHead(), "1");
    list.addPost(list.getTail(), "4");
    list.addPre(list.getTail(), "3");
    EXPECT_EQ(forwardValues(list), (vector<string>{"1", "2", "3", "4"}));

    vector<string> backward;
    for (auto node = std::as_const(list).getTail(); node; node = node->prev) {
        backward.push_back(node->value);
    }
    EXPECT_EQ(backward, (vector<string>{"4", "3", "2", "1"}));

    list.removePre(list.find("3"));
    list.removePost(list.find("3"));
    list.removeFront();
    ASSERT_NE(list.getHead(), nullptr);
    EXPECT_EQ(list.getHead(), list.getTail());
    EXPECT_EQ(list.getHead()->value, "3");
    EXPECT_EQ(list.getHead()->prev, nullptr);
    EXPECT_EQ(list.getHead()->next, nullptr);
    list.removeBack();
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.getTail(), nullptr);
}

TEST(DoublyLinkedListTest, HandlesEmptyOperationsAndCopiesWithoutAliasing) {
    DoublyLinkedList<string> list;
    list.removeFront();
    list.removeBack();
    list.addPre(nullptr, "1");
    list.addPost(nullptr, "1");
    list.removePre(nullptr);
    list.removePost(nullptr);
    list.removeByValue("1");
    EXPECT_TRUE(list.isEmpty());

    for (const char* value : {"1", "1", "2", "1", "3", "1"}) list.addBack(value);
    list.removeByValue(list.getHead()->value);
    EXPECT_FALSE(list.contain("1"));
    EXPECT_TRUE(list.contain("3"));

    DoublyLinkedList<string> copy;
    copy = list;
    list.clear();
    EXPECT_TRUE(list.isEmpty());
    DoublyLinkedList<string> moved = std::move(copy);
    EXPECT_TRUE(copy.isEmpty());
    EXPECT_EQ(forwardValues(moved), (vector<string>{"2", "3"}));
    ostringstream text;
    moved.print(text);
    EXPECT_EQ(text.str(), "DLL: 2 3 \n");
}

TEST(StackTest, RemovesNewestItemFirstAndRejectsEmptyAccess) {
    Stack<string> stack;
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_THROW(stack.pop(), out_of_range);
    EXPECT_THROW(stack.top(), out_of_range);
    stack.push("a");
    stack.push("b");
    EXPECT_EQ(stack.top(), "b");

    ostringstream text;
    stack.print(text);
    EXPECT_EQ(text.str(), "Stack: b a \n");
    EXPECT_EQ(stack.pop(), "b");
    EXPECT_EQ(stack.pop(), "a");
    stack.push("c");
    stack.clear();
    EXPECT_TRUE(stack.isEmpty());
}

TEST(QueueTest, RemovesOldestItemFirstAndSupportsRefill) {
    Queue<string> queue;
    EXPECT_TRUE(queue.isEmpty());
    EXPECT_THROW(queue.pop(), out_of_range);
    EXPECT_THROW(queue.front(), out_of_range);
    queue.push("first");
    queue.push("second");
    EXPECT_EQ(queue.front(), "first");

    ostringstream text;
    queue.print(text);
    EXPECT_EQ(text.str(), "Queue: first second \n");
    EXPECT_EQ(queue.pop(), "first");
    EXPECT_EQ(queue.pop(), "second");
    queue.push("third");
    EXPECT_EQ(queue.front(), "third");
    queue.clear();
    EXPECT_TRUE(queue.isEmpty());
}

TEST(SequenceTest, PreservesEmptyStringsAsElements) {
    Array<string> array;
    array.push("");
    EXPECT_EQ(array.size(), 1u);
    EXPECT_TRUE(array.get(0).empty());

    Stack<string> stack;
    stack.push("");
    EXPECT_FALSE(stack.isEmpty());
    EXPECT_TRUE(stack.pop().empty());

    Queue<string> queue;
    queue.push("");
    EXPECT_FALSE(queue.isEmpty());
    EXPECT_TRUE(queue.pop().empty());
}

TEST(CompleteBinaryTreeTest, InsertsInLevelOrderAndFindsValues) {
    CompleteBinaryTree tree;
    EXPECT_TRUE(tree.isEmpty());
    EXPECT_TRUE(tree.isComplete());
    EXPECT_FALSE(tree.contains(10));
    EXPECT_TRUE(tree.getValuesBFS().empty());
    ostringstream empty;
    tree.print(empty);
    EXPECT_EQ(empty.str(), "Tree is empty\n");

    for (int value : {10, -20, 0, 40}) {
        tree.insert(value);
        EXPECT_TRUE(tree.isComplete());
    }
    EXPECT_EQ(tree.size(), 4u);
    EXPECT_EQ(tree.getValuesBFS(), (vector<int>{10, -20, 0, 40}));
    EXPECT_TRUE(tree.contains(40));
    EXPECT_TRUE(tree.contains(0));
    EXPECT_FALSE(tree.contains(-1));

    ostringstream text;
    tree.print(text);
    EXPECT_EQ(text.str(), "Tree (BFS): 10 -20 0 40 \n");
}

TEST(CompleteBinaryTreeTest, SupportsIndependentCopiesAndCanBeReusedAfterMove) {
    CompleteBinaryTree original;
    for (int i = 0; i < 128; ++i) original.insert(i);

    CompleteBinaryTree copy;
    copy = original;
    CompleteBinaryTree moved(std::move(original));
    EXPECT_TRUE(original.isEmpty());
    EXPECT_EQ(original.size(), 0u);
    EXPECT_EQ(moved.size(), 128u);
    moved.clear();

    auto values = copy.getValuesBFS();
    ASSERT_EQ(values.size(), 128u);
    for (int i = 0; i < 128; ++i) EXPECT_EQ(values.at(i), i);
    original.insert(1000);
    EXPECT_EQ(original.getValuesBFS(), (vector<int>{1000}));
}

static size_t constantHash(const string&) { return 0; }

TEST(HashTableTest, UpdatesAndRemovesCollidingKeys) {
    HashTable<string, string, decltype(&constantHash)> table(constantHash);
    EXPECT_EQ(table.find("missing"), nullptr);
    EXPECT_FALSE(table.remove("missing"));
    EXPECT_TRUE(table.put("first", "one"));
    EXPECT_TRUE(table.put("second", ""));
    EXPECT_FALSE(table.put("first", "updated"));
    const auto* value = table.find("first");
    ASSERT_NE(value, nullptr);
    EXPECT_EQ(*value, "updated");
    const auto* emptyValue = table.find("second");
    ASSERT_NE(emptyValue, nullptr);
    EXPECT_TRUE(emptyValue->empty());
    EXPECT_TRUE(table.remove("first"));
    EXPECT_TRUE(table.remove("second"));
    EXPECT_EQ(table.find("first"), nullptr);
    EXPECT_EQ(table.size(), 0u);
}

TEST(HashTableTest, RetainsCollidingEntriesDuringGrowth) {
    HashTable<string, string, decltype(&constantHash)> table(constantHash);
    const auto capacity = table.capacity();
    for (int i = 0; i < 100; ++i) ASSERT_TRUE(table.put(std::to_string(i), std::to_string(i)));

    EXPECT_GT(table.capacity(), capacity);
    EXPECT_EQ(table.size(), 100u);
    for (int i = 0; i < 100; ++i) {
        const auto* value = table.find(std::to_string(i));
        ASSERT_NE(value, nullptr);
        EXPECT_EQ(*value, std::to_string(i));
    }
}

TEST(HashTableTest, LooksUpKeysWithTheDefaultHash) {
    HashTable<> table;
    for (int i = 0; i < 300; ++i) ASSERT_TRUE(table.put(std::to_string(i), std::to_string(i * 2)));
    for (int i = 0; i < 300; ++i) {
        const auto* value = table.find(std::to_string(i));
        ASSERT_NE(value, nullptr);
        EXPECT_EQ(*value, std::to_string(i * 2));
    }
}

TEST(BinarySerializationTest, ArrayRoundTripPreservesAllStringBytes) {
    Array<string> original{"", "line one\nline two", string("a\0b", 3), string(5000, 'x')};
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadBinary(file);
    EXPECT_EQ(restored.size(), 4u);
    EXPECT_EQ(restored.get(0), "");
    EXPECT_EQ(restored.get(1), "line one\nline two");
    EXPECT_EQ(restored.get(2), string("a\0b", 3));
    EXPECT_EQ(restored.get(3), string(5000, 'x'));
}

TEST(BinarySerializationTest, SinglyLinkedListRoundTripPreservesOrder) {
    SinglyLinkedList<string> original;
    original.addBack("first");
    original.addBack("");
    original.addBack("last");
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    SinglyLinkedList<string> restored;
    restored.addBack("stale");
    restored.loadBinary(file);
    EXPECT_EQ(forwardValues(restored), (vector<string>{"first", "", "last"}));
}

TEST(BinarySerializationTest, DoublyLinkedListRoundTripPreservesBothLinks) {
    DoublyLinkedList<string> original;
    original.addBack("first");
    original.addBack("last");
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    DoublyLinkedList<string> restored;
    restored.addBack("stale");
    restored.loadBinary(file);
    EXPECT_EQ(forwardValues(restored), (vector<string>{"first", "last"}));
    ASSERT_NE(restored.getTail(), nullptr);
    EXPECT_EQ(restored.getTail()->prev, restored.getHead());
}

TEST(BinarySerializationTest, StackRoundTripPreservesPopOrder) {
    Stack<string> original;
    original.push("bottom");
    original.push("middle");
    original.push("top");
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    Stack<string> restored;
    restored.push("stale");
    restored.loadBinary(file);
    EXPECT_EQ(restored.pop(), "top");
    EXPECT_EQ(restored.pop(), "middle");
    EXPECT_EQ(restored.pop(), "bottom");
    EXPECT_TRUE(restored.isEmpty());
}

TEST(BinarySerializationTest, QueueRoundTripPreservesPopOrder) {
    Queue<string> original;
    original.push("first");
    original.push("middle");
    original.push("last");
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    Queue<string> restored;
    restored.push("stale");
    restored.loadBinary(file);
    EXPECT_EQ(restored.pop(), "first");
    EXPECT_EQ(restored.pop(), "middle");
    EXPECT_EQ(restored.pop(), "last");
    EXPECT_TRUE(restored.isEmpty());
}

TEST(BinarySerializationTest, TreeRoundTripPreservesSignedValuesAndLevelOrder) {
    CompleteBinaryTree original;
    for (int value : {-42, 0, 12345, -1, 0}) original.insert(value);
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    CompleteBinaryTree restored;
    restored.insert(99);
    restored.loadBinary(file);
    EXPECT_EQ(restored.getValuesBFS(), (vector<int>{-42, 0, 12345, -1, 0}));
    EXPECT_TRUE(restored.isComplete());
}

TEST(BinarySerializationTest, HashTableRoundTripPreservesCollidingEntries) {
    HashTable<string, string, decltype(&constantHash)> original(constantHash);
    original.put("", "empty key");
    original.put("second", "");
    for (int i = 0; i < 10; ++i) original.put("extra-" + std::to_string(i), "value");
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    HashTable<string, string, decltype(&constantHash)> restored(constantHash);
    restored.put("stale", "old value");
    restored.loadBinary(file);
    EXPECT_EQ(restored.size(), 12u);
    EXPECT_EQ(restored.capacity(), original.capacity());
    EXPECT_EQ(restored.find("stale"), nullptr);
    const auto* first = restored.find("");
    const auto* second = restored.find("second");
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(*first, "empty key");
    EXPECT_EQ(*second, "");
}

TEST(BinarySerializationTest, EmptyRecordReplacesExistingData) {
    Array<string> empty;
    stringstream file(ios::in | ios::out | ios::binary);
    empty.saveBinary(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadBinary(file);
    EXPECT_EQ(restored.size(), 0u);
}

TEST(BinarySerializationTest, RejectsTruncationWithoutReplacingData) {
    Array<string> original{"first", "second"};
    ostringstream file(ios::out | ios::binary);
    original.saveBinary(file);
    auto bytes = file.str();
    bytes.pop_back();
    istringstream input(bytes, ios::in | ios::binary);

    Array<string> restored{"keep me"};
    EXPECT_THROW(restored.loadBinary(input), runtime_error);
    EXPECT_EQ(restored.size(), 1u);
    EXPECT_EQ(restored.get(0), "keep me");
}

TEST(BinarySerializationTest, RejectsWrongTypeOrVersionWithoutReplacingData) {
    Queue<string> source;
    source.push("new value");
    ostringstream file(ios::out | ios::binary);
    source.saveBinary(file);

    Stack<string> stack;
    stack.push("old stack value");
    istringstream wrongType(file.str(), ios::in | ios::binary);
    EXPECT_THROW(stack.loadBinary(wrongType), runtime_error);
    EXPECT_EQ(stack.top(), "old stack value");

    Queue<string> queue;
    queue.push("old queue value");
    auto bytes = file.str();
    bytes[4] = 99;
    istringstream wrongVersion(bytes, ios::in | ios::binary);
    EXPECT_THROW(queue.loadBinary(wrongVersion), runtime_error);
    EXPECT_EQ(queue.front(), "old queue value");
}

TEST(BinarySerializationTest, RejectsTruncatedHashEntryWithoutReplacingData) {
    HashTable<string, string, decltype(&constantHash)> source(constantHash);
    source.put("test", "new value");
    ostringstream file(ios::out | ios::binary);
    source.saveBinary(file);
    auto bytes = file.str();
    bytes.pop_back();
    istringstream input(bytes, ios::in | ios::binary);

    HashTable<string, string, decltype(&constantHash)> restored(constantHash);
    restored.put("test", "old value");
    EXPECT_THROW(restored.loadBinary(input), runtime_error);
    const auto* value = restored.find("test");
    ASSERT_NE(value, nullptr);
    EXPECT_EQ(*value, "old value");
}

TEST(BinarySerializationTest, TypedArrayRoundTripAndMismatchedTypeRejection) {
    Array<int> original{-42, 0, 12345};
    ostringstream file(ios::out | ios::binary);
    original.saveBinary(file);

    istringstream input(file.str(), ios::in | ios::binary);
    Array<int> restored;
    restored.loadBinary(input);
    EXPECT_EQ(restored.size(), 3u);
    EXPECT_EQ(restored.get(0), -42);
    EXPECT_EQ(restored.get(2), 12345);

    istringstream wrongType(file.str(), ios::in | ios::binary);
    Array<unsigned int> differentArray{7u};
    EXPECT_THROW(differentArray.loadBinary(wrongType), runtime_error);
    EXPECT_EQ(differentArray.get(0), 7u);
}

TEST(BinarySerializationTest, TypedStackAndQueueRoundTrip) {
    Stack<bool> originalStack;
    originalStack.push(false);
    originalStack.push(true);

    Queue<char> originalQueue;
    originalQueue.push('x');
    originalQueue.push('\0');

    stringstream file(ios::in | ios::out | ios::binary);
    originalStack.saveBinary(file);
    originalQueue.saveBinary(file);
    file.seekg(0);

    Stack<bool> stack;
    Queue<char> queue;
    stack.loadBinary(file);
    queue.loadBinary(file);
    EXPECT_TRUE(stack.pop());
    EXPECT_TRUE(!stack.pop());
    EXPECT_TRUE(stack.isEmpty());
    EXPECT_EQ(queue.pop(), 'x');
    EXPECT_EQ(queue.pop(), '\0');
    EXPECT_TRUE(queue.isEmpty());
}

TEST(BinarySerializationTest, HashTableRoundTripSupportsNonStringTypes) {
    HashTable<unsigned int, bool> original;
    original.put(123u, true);
    original.put(7u, false);
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    HashTable<unsigned int, bool> restored;
    restored.loadBinary(file);
    EXPECT_EQ(restored.size(), 2u);
    const auto* yes = restored.find(123u);
    const auto* no = restored.find(7u);
    ASSERT_NE(yes, nullptr);
    ASSERT_NE(no, nullptr);
    EXPECT_TRUE(*yes);
    EXPECT_TRUE(!*no);
}

TEST(BinarySerializationTest, ReadsPreviousHashTableRecordType) {
    HashTable<> original;
    original.put("old key", "old value");
    ostringstream file(ios::out | ios::binary);
    original.saveBinary(file);
    auto bytes = file.str();
    bytes[5] = 8; // Идентификатор второй хеш-таблицы в версии 1.
    istringstream input(bytes, ios::in | ios::binary);

    HashTable<> restored;
    restored.loadBinary(input);
    const auto* value = restored.find("old key");
    ASSERT_NE(value, nullptr);
    EXPECT_EQ(*value, "old value");
}

TEST(BinarySerializationTest, TextArrayRoundTripPreservesAllStringBytes) {
    Array<string> original{"", "line one\nline two", string("a\0b", 3), string(5000, 'x')};
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadText(file);
    EXPECT_EQ(restored.size(), 4u);
    EXPECT_EQ(restored.get(0), "");
    EXPECT_EQ(restored.get(1), "line one\nline two");
    EXPECT_EQ(restored.get(2), string("a\0b", 3));
    EXPECT_EQ(restored.get(3), string(5000, 'x'));
}

TEST(BinarySerializationTest, TextSinglyLinkedListRoundTripPreservesOrder) {
    SinglyLinkedList<string> original;
    original.addBack("first");
    original.addBack("");
    original.addBack("last");
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    SinglyLinkedList<string> restored;
    restored.addBack("stale");
    restored.loadText(file);
    EXPECT_EQ(forwardValues(restored), (vector<string>{"first", "", "last"}));
}

TEST(BinarySerializationTest, TextDoublyLinkedListRoundTripPreservesBothLinks) {
    DoublyLinkedList<string> original;
    original.addBack("first");
    original.addBack("last");
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    DoublyLinkedList<string> restored;
    restored.addBack("stale");
    restored.loadText(file);
    EXPECT_EQ(forwardValues(restored), (vector<string>{"first", "last"}));
    ASSERT_NE(restored.getTail(), nullptr);
    EXPECT_EQ(restored.getTail()->prev, restored.getHead());
}

TEST(BinarySerializationTest, TextStackRoundTripPreservesPopOrder) {
    Stack<string> original;
    original.push("bottom");
    original.push("middle");
    original.push("top");
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    Stack<string> restored;
    restored.push("stale");
    restored.loadText(file);
    EXPECT_EQ(restored.pop(), "top");
    EXPECT_EQ(restored.pop(), "middle");
    EXPECT_EQ(restored.pop(), "bottom");
    EXPECT_TRUE(restored.isEmpty());
}

TEST(BinarySerializationTest, TextQueueRoundTripPreservesPopOrder) {
    Queue<string> original;
    original.push("first");
    original.push("middle");
    original.push("last");
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    Queue<string> restored;
    restored.push("stale");
    restored.loadText(file);
    EXPECT_EQ(restored.pop(), "first");
    EXPECT_EQ(restored.pop(), "middle");
    EXPECT_EQ(restored.pop(), "last");
    EXPECT_TRUE(restored.isEmpty());
}

TEST(BinarySerializationTest, TextTreeRoundTripPreservesSignedValuesAndLevelOrder) {
    CompleteBinaryTree original;
    for (int value : {-42, 0, 12345, -1, 0}) original.insert(value);
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    CompleteBinaryTree restored;
    restored.insert(99);
    restored.loadText(file);
    EXPECT_EQ(restored.getValuesBFS(), (vector<int>{-42, 0, 12345, -1, 0}));
    EXPECT_TRUE(restored.isComplete());
}

TEST(BinarySerializationTest, TextHashTableRoundTripPreservesCollidingEntries) {
    HashTable<string, string, decltype(&constantHash)> original(constantHash);
    original.put("", "empty key");
    original.put("second", "");
    for (int i = 0; i < 10; ++i) original.put("extra-" + std::to_string(i), "value");
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    HashTable<string, string, decltype(&constantHash)> restored(constantHash);
    restored.put("stale", "old value");
    restored.loadText(file);
    EXPECT_EQ(restored.size(), 12u);
    EXPECT_EQ(restored.capacity(), original.capacity());
    EXPECT_EQ(restored.find("stale"), nullptr);
    const auto* first = restored.find("");
    const auto* second = restored.find("second");
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(*first, "empty key");
    EXPECT_EQ(*second, "");
}

TEST(BinarySerializationTest, TextRejectsTruncationWithoutReplacingData) {
    Array<string> original{"first", "second"};
    ostringstream file(ios::out);
    original.saveText(file);
    auto bytes = file.str();
    bytes.resize(bytes.size() - 3);
    istringstream input(bytes, ios::in);

    Array<string> restored{"keep me"};
    EXPECT_THROW(restored.loadText(input), runtime_error);
    EXPECT_EQ(restored.size(), 1u);
    EXPECT_EQ(restored.get(0), "keep me");
}
