#include "adt/array.h"
#include "adt/dll.h"
#include "adt/hash_table.h"
#include "adt/queue.h"
#include "adt/sll.h"
#include "adt/stack.h"
#include "adt/tree.h"

#include <catch2/catch_test_macros.hpp>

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

TEST_CASE("ArrayTest.InsertsRemovesAndReplacesAcrossCapacityChanges", "[ArrayTest]") {
    Array<string> array;
    array.push("10");
    array.push(array.get(0));
    array.insert(1, "20");
    array.insert(array.size(), "30");
    array.remove(2);
    array.replace(0, "40");
    array.reserve(100);
    array.reserve(10);

    REQUIRE(array.size() == 3u);
    CHECK(array.get(0) == "40");
    CHECK(array.get(1) == "20");
    CHECK(array.get(2) == "30");
}

TEST_CASE("ArrayTest.CopiesMovesAndProvidesConstAndMutableIterators", "[ArrayTest]") {
    Array<string> emptyStrings(2);
    CHECK(emptyStrings.get(0) == "");
    CHECK(emptyStrings.get(1) == "");

    Array<string> original{"3", "1", "2"};
    std::sort(original.begin(), original.end());
    const Array<string> copy = original;
    CHECK(vector<string>(copy.begin(), copy.end()) == (vector<string>{"1", "2", "3"}));
    CHECK(copy.get(1) == "2");

    emptyStrings = std::move(original);
    CHECK(original.size() == 0u);
    CHECK(emptyStrings.size() == 3u);
    emptyStrings.replace(0, "9");
    CHECK(copy.get(0) == "1");
}

TEST_CASE("ArrayTest.RejectsInvalidIndexesAndPrintsContents", "[ArrayTest]") {
    Array<string> array;
    CHECK(array.begin() == array.end());
    CHECK(std::as_const(array).begin() == std::as_const(array).end());
    CHECK_THROWS_AS(array.insert(1, "x"), out_of_range);
    CHECK_THROWS_AS(array.get(0), out_of_range);
    CHECK_THROWS_AS(std::as_const(array).get(0), out_of_range);
    CHECK_THROWS_AS(array.remove(0), out_of_range);
    CHECK_THROWS_AS(array.replace(0, "x"), out_of_range);

    array.push("one");
    ostringstream text;
    array.print(text);
    CHECK(text.str() == "Array: \narray[0] = one\n");
}

TEST_CASE("ArrayTest.AcceptsAnAliasedValueDuringInsertion", "[ArrayTest]") {
    Array<string> array{"first", "second"};
    array.insert(0, array.get(1));
    REQUIRE(array.size() == 3u);
    CHECK(array.get(0) == "second");
    CHECK(array.get(1) == "first");
    CHECK(array.get(2) == "second");
}

TEST_CASE("SinglyLinkedListTest.InsertsAndRemovesAroundNodes", "[SinglyLinkedListTest]") {
    SinglyLinkedList<string> list;
    list.addBack("2");
    list.addPre(list.getHead(), "1");
    list.addPost(list.find("2"), "4");
    list.addPre(list.find("4"), "3");
    CHECK(forwardValues(list) == (vector<string>{"1", "2", "3", "4"}));

    list.removePre(list.find("4"));
    list.removePre(list.find("2"));
    list.removePost(list.find("2"));
    REQUIRE(forwardValues(list) == (vector<string>{"2"}));
    list.removePre(list.getHead());
    list.removePost(list.getHead());
    list.removeBack();
    CHECK(list.isEmpty());
    list.addBack("5");
    CHECK(forwardValues(list) == (vector<string>{"5"}));
}

TEST_CASE("SinglyLinkedListTest.RemovesRepeatedValuesAndOwnsItsCopies", "[SinglyLinkedListTest]") {
    SinglyLinkedList<string> list;
    list.removeFront();
    list.removeBack();
    list.addPost(nullptr, "1");
    list.addPre(nullptr, "1");
    list.removePost(nullptr);
    list.removePre(nullptr);
    CHECK(list.isEmpty());

    for (const char* value : {"1", "1", "2", "1", "3", "1"}) list.addBack(value);
    list.removeByValue(list.getHead()->value);
    list.removeByValue("7");
    CHECK_FALSE(list.contain("1"));
    CHECK(list.contain("2"));
    CHECK(forwardValues(list) == (vector<string>{"2", "3"}));

    SinglyLinkedList<string> copy = list;
    copy.removeBack();
    CHECK(forwardValues(copy) == (vector<string>{"2"}));
    CHECK(forwardValues(list) == (vector<string>{"2", "3"}));
    copy = std::move(list);
    CHECK(list.isEmpty());
    ostringstream text;
    copy.print(text);
    CHECK(text.str() == "SLL: 2 3 \n");
    copy.clear();
    CHECK(copy.isEmpty());
}

TEST_CASE("DoublyLinkedListTest.PreservesLinksWhenEditingAtBothEndsAndInTheMiddle", "[DoublyLinkedListTest]") {
    DoublyLinkedList<string> list;
    list.addFront("2");
    list.addPre(list.getHead(), "1");
    list.addPost(list.getTail(), "4");
    list.addPre(list.getTail(), "3");
    CHECK(forwardValues(list) == (vector<string>{"1", "2", "3", "4"}));

    vector<string> backward;
    for (auto node = std::as_const(list).getTail(); node; node = node->prev) {
        backward.push_back(node->value);
    }
    CHECK(backward == (vector<string>{"4", "3", "2", "1"}));

    list.removePre(list.find("3"));
    list.removePost(list.find("3"));
    list.removeFront();
    REQUIRE(list.getHead() != nullptr);
    CHECK(list.getHead() == list.getTail());
    CHECK(list.getHead()->value == "3");
    CHECK(list.getHead()->prev == nullptr);
    CHECK(list.getHead()->next == nullptr);
    list.removeBack();
    CHECK(list.isEmpty());
    CHECK(list.getTail() == nullptr);
}

TEST_CASE("DoublyLinkedListTest.HandlesEmptyOperationsAndCopiesWithoutAliasing", "[DoublyLinkedListTest]") {
    DoublyLinkedList<string> list;
    list.removeFront();
    list.removeBack();
    list.addPre(nullptr, "1");
    list.addPost(nullptr, "1");
    list.removePre(nullptr);
    list.removePost(nullptr);
    list.removeByValue("1");
    CHECK(list.isEmpty());

    for (const char* value : {"1", "1", "2", "1", "3", "1"}) list.addBack(value);
    list.removeByValue(list.getHead()->value);
    CHECK_FALSE(list.contain("1"));
    CHECK(list.contain("3"));

    DoublyLinkedList<string> copy;
    copy = list;
    list.clear();
    CHECK(list.isEmpty());
    DoublyLinkedList<string> moved = std::move(copy);
    CHECK(copy.isEmpty());
    CHECK(forwardValues(moved) == (vector<string>{"2", "3"}));
    ostringstream text;
    moved.print(text);
    CHECK(text.str() == "DLL: 2 3 \n");
}

TEST_CASE("StackTest.RemovesNewestItemFirstAndRejectsEmptyAccess", "[StackTest]") {
    Stack<string> stack;
    CHECK(stack.isEmpty());
    CHECK_THROWS_AS(stack.pop(), out_of_range);
    CHECK_THROWS_AS(stack.top(), out_of_range);
    stack.push("a");
    stack.push("b");
    CHECK(stack.top() == "b");

    ostringstream text;
    stack.print(text);
    CHECK(text.str() == "Stack: b a \n");
    CHECK(stack.pop() == "b");
    CHECK(stack.pop() == "a");
    stack.push("c");
    stack.clear();
    CHECK(stack.isEmpty());
}

TEST_CASE("QueueTest.RemovesOldestItemFirstAndSupportsRefill", "[QueueTest]") {
    Queue<string> queue;
    CHECK(queue.isEmpty());
    CHECK_THROWS_AS(queue.pop(), out_of_range);
    CHECK_THROWS_AS(queue.front(), out_of_range);
    queue.push("first");
    queue.push("second");
    CHECK(queue.front() == "first");

    ostringstream text;
    queue.print(text);
    CHECK(text.str() == "Queue: first second \n");
    CHECK(queue.pop() == "first");
    CHECK(queue.pop() == "second");
    queue.push("third");
    CHECK(queue.front() == "third");
    queue.clear();
    CHECK(queue.isEmpty());
}

TEST_CASE("SequenceTest.PreservesEmptyStringsAsElements", "[SequenceTest]") {
    Array<string> array;
    array.push("");
    CHECK(array.size() == 1u);
    CHECK(array.get(0).empty());

    Stack<string> stack;
    stack.push("");
    CHECK_FALSE(stack.isEmpty());
    CHECK(stack.pop().empty());

    Queue<string> queue;
    queue.push("");
    CHECK_FALSE(queue.isEmpty());
    CHECK(queue.pop().empty());
}

TEST_CASE("CompleteBinaryTreeTest.InsertsInLevelOrderAndFindsValues", "[CompleteBinaryTreeTest]") {
    CompleteBinaryTree tree;
    CHECK(tree.isEmpty());
    CHECK(tree.isComplete());
    CHECK_FALSE(tree.contains(10));
    CHECK(tree.getValuesBFS().empty());
    ostringstream empty;
    tree.print(empty);
    CHECK(empty.str() == "Tree is empty\n");

    for (int value : {10, -20, 0, 40}) {
        tree.insert(value);
        CHECK(tree.isComplete());
    }
    CHECK(tree.size() == 4u);
    CHECK(tree.getValuesBFS() == (vector<int>{10, -20, 0, 40}));
    CHECK(tree.contains(40));
    CHECK(tree.contains(0));
    CHECK_FALSE(tree.contains(-1));

    ostringstream text;
    tree.print(text);
    CHECK(text.str() == "Tree (BFS): 10 -20 0 40 \n");
}

TEST_CASE("CompleteBinaryTreeTest.SupportsIndependentCopiesAndCanBeReusedAfterMove", "[CompleteBinaryTreeTest]") {
    CompleteBinaryTree original;
    for (int i = 0; i < 128; ++i) original.insert(i);

    CompleteBinaryTree copy;
    copy = original;
    CompleteBinaryTree moved(std::move(original));
    CHECK(original.isEmpty());
    CHECK(original.size() == 0u);
    CHECK(moved.size() == 128u);
    moved.clear();

    auto values = copy.getValuesBFS();
    REQUIRE(values.size() == 128u);
    for (int i = 0; i < 128; ++i) CHECK(values.at(i) == i);
    original.insert(1000);
    CHECK(original.getValuesBFS() == (vector<int>{1000}));
}

static size_t constantHash(const string&) { return 0; }

TEST_CASE("HashTableTest.UpdatesAndRemovesCollidingKeys", "[HashTableTest]") {
    HashTable<string, string, decltype(&constantHash)> table(constantHash);
    CHECK(table.find("missing") == nullptr);
    CHECK_FALSE(table.remove("missing"));
    CHECK(table.put("first", "one"));
    CHECK(table.put("second", ""));
    CHECK_FALSE(table.put("first", "updated"));
    const auto* value = table.find("first");
    REQUIRE(value != nullptr);
    CHECK(*value == "updated");
    const auto* emptyValue = table.find("second");
    REQUIRE(emptyValue != nullptr);
    CHECK(emptyValue->empty());
    CHECK(table.remove("first"));
    CHECK(table.remove("second"));
    CHECK(table.find("first") == nullptr);
    CHECK(table.size() == 0u);
}

TEST_CASE("HashTableTest.RetainsCollidingEntriesDuringGrowth", "[HashTableTest]") {
    HashTable<string, string, decltype(&constantHash)> table(constantHash);
    const auto capacity = table.capacity();
    for (int i = 0; i < 100; ++i) REQUIRE(table.put(std::to_string(i), std::to_string(i)));

    CHECK(table.capacity() > capacity);
    CHECK(table.size() == 100u);
    for (int i = 0; i < 100; ++i) {
        const auto* value = table.find(std::to_string(i));
        REQUIRE(value != nullptr);
        CHECK(*value == std::to_string(i));
    }
}

TEST_CASE("HashTableTest.LooksUpKeysWithTheDefaultHash", "[HashTableTest]") {
    HashTable<> table;
    for (int i = 0; i < 300; ++i) REQUIRE(table.put(std::to_string(i), std::to_string(i * 2)));
    for (int i = 0; i < 300; ++i) {
        const auto* value = table.find(std::to_string(i));
        REQUIRE(value != nullptr);
        CHECK(*value == std::to_string(i * 2));
    }
}

TEST_CASE("BinarySerializationTest.ArrayRoundTripPreservesAllStringBytes", "[BinarySerializationTest]") {
    Array<string> original{"", "line one\nline two", string("a\0b", 3), string(5000, 'x')};
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadBinary(file);
    CHECK(restored.size() == 4u);
    CHECK(restored.get(0) == "");
    CHECK(restored.get(1) == "line one\nline two");
    CHECK(restored.get(2) == string("a\0b", 3));
    CHECK(restored.get(3) == string(5000, 'x'));
}

TEST_CASE("BinarySerializationTest.SinglyLinkedListRoundTripPreservesOrder", "[BinarySerializationTest]") {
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
    CHECK(forwardValues(restored) == (vector<string>{"first", "", "last"}));
}

TEST_CASE("BinarySerializationTest.DoublyLinkedListRoundTripPreservesBothLinks", "[BinarySerializationTest]") {
    DoublyLinkedList<string> original;
    original.addBack("first");
    original.addBack("last");
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    DoublyLinkedList<string> restored;
    restored.addBack("stale");
    restored.loadBinary(file);
    CHECK(forwardValues(restored) == (vector<string>{"first", "last"}));
    REQUIRE(restored.getTail() != nullptr);
    CHECK(restored.getTail()->prev == restored.getHead());
}

TEST_CASE("BinarySerializationTest.StackRoundTripPreservesPopOrder", "[BinarySerializationTest]") {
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
    CHECK(restored.pop() == "top");
    CHECK(restored.pop() == "middle");
    CHECK(restored.pop() == "bottom");
    CHECK(restored.isEmpty());
}

TEST_CASE("BinarySerializationTest.QueueRoundTripPreservesPopOrder", "[BinarySerializationTest]") {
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
    CHECK(restored.pop() == "first");
    CHECK(restored.pop() == "middle");
    CHECK(restored.pop() == "last");
    CHECK(restored.isEmpty());
}

TEST_CASE("BinarySerializationTest.TreeRoundTripPreservesSignedValuesAndLevelOrder", "[BinarySerializationTest]") {
    CompleteBinaryTree original;
    for (int value : {-42, 0, 12345, -1, 0}) original.insert(value);
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    CompleteBinaryTree restored;
    restored.insert(99);
    restored.loadBinary(file);
    CHECK(restored.getValuesBFS() == (vector<int>{-42, 0, 12345, -1, 0}));
    CHECK(restored.isComplete());
}

TEST_CASE("BinarySerializationTest.HashTableRoundTripPreservesCollidingEntries", "[BinarySerializationTest]") {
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
    CHECK(restored.size() == 12u);
    CHECK(restored.capacity() == original.capacity());
    CHECK(restored.find("stale") == nullptr);
    const auto* first = restored.find("");
    const auto* second = restored.find("second");
    REQUIRE(first != nullptr);
    REQUIRE(second != nullptr);
    CHECK(*first == "empty key");
    CHECK(*second == "");
}

TEST_CASE("BinarySerializationTest.EmptyRecordReplacesExistingData", "[BinarySerializationTest]") {
    Array<string> empty;
    stringstream file(ios::in | ios::out | ios::binary);
    empty.saveBinary(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadBinary(file);
    CHECK(restored.size() == 0u);
}

TEST_CASE("BinarySerializationTest.RejectsTruncationWithoutReplacingData", "[BinarySerializationTest]") {
    Array<string> original{"first", "second"};
    ostringstream file(ios::out | ios::binary);
    original.saveBinary(file);
    auto bytes = file.str();
    bytes.pop_back();
    istringstream input(bytes, ios::in | ios::binary);

    Array<string> restored{"keep me"};
    CHECK_THROWS_AS(restored.loadBinary(input), runtime_error);
    CHECK(restored.size() == 1u);
    CHECK(restored.get(0) == "keep me");
}

TEST_CASE("BinarySerializationTest.RejectsWrongTypeOrVersionWithoutReplacingData", "[BinarySerializationTest]") {
    Queue<string> source;
    source.push("new value");
    ostringstream file(ios::out | ios::binary);
    source.saveBinary(file);

    Stack<string> stack;
    stack.push("old stack value");
    istringstream wrongType(file.str(), ios::in | ios::binary);
    CHECK_THROWS_AS(stack.loadBinary(wrongType), runtime_error);
    CHECK(stack.top() == "old stack value");

    Queue<string> queue;
    queue.push("old queue value");
    auto bytes = file.str();
    bytes[4] = 99;
    istringstream wrongVersion(bytes, ios::in | ios::binary);
    CHECK_THROWS_AS(queue.loadBinary(wrongVersion), runtime_error);
    CHECK(queue.front() == "old queue value");
}

TEST_CASE("BinarySerializationTest.RejectsTruncatedHashEntryWithoutReplacingData", "[BinarySerializationTest]") {
    HashTable<string, string, decltype(&constantHash)> source(constantHash);
    source.put("test", "new value");
    ostringstream file(ios::out | ios::binary);
    source.saveBinary(file);
    auto bytes = file.str();
    bytes.pop_back();
    istringstream input(bytes, ios::in | ios::binary);

    HashTable<string, string, decltype(&constantHash)> restored(constantHash);
    restored.put("test", "old value");
    CHECK_THROWS_AS(restored.loadBinary(input), runtime_error);
    const auto* value = restored.find("test");
    REQUIRE(value != nullptr);
    CHECK(*value == "old value");
}

TEST_CASE("BinarySerializationTest.TypedArrayRoundTripAndMismatchedTypeRejection", "[BinarySerializationTest]") {
    Array<int> original{-42, 0, 12345};
    ostringstream file(ios::out | ios::binary);
    original.saveBinary(file);

    istringstream input(file.str(), ios::in | ios::binary);
    Array<int> restored;
    restored.loadBinary(input);
    CHECK(restored.size() == 3u);
    CHECK(restored.get(0) == -42);
    CHECK(restored.get(2) == 12345);

    istringstream wrongType(file.str(), ios::in | ios::binary);
    Array<unsigned int> differentArray{7u};
    CHECK_THROWS_AS(differentArray.loadBinary(wrongType), runtime_error);
    CHECK(differentArray.get(0) == 7u);
}

TEST_CASE("BinarySerializationTest.TypedStackAndQueueRoundTrip", "[BinarySerializationTest]") {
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
    CHECK(stack.pop());
    CHECK(!stack.pop());
    CHECK(stack.isEmpty());
    CHECK(queue.pop() == 'x');
    CHECK(queue.pop() == '\0');
    CHECK(queue.isEmpty());
}

TEST_CASE("BinarySerializationTest.HashTableRoundTripSupportsNonStringTypes", "[BinarySerializationTest]") {
    HashTable<unsigned int, bool> original;
    original.put(123u, true);
    original.put(7u, false);
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    HashTable<unsigned int, bool> restored;
    restored.loadBinary(file);
    CHECK(restored.size() == 2u);
    const auto* yes = restored.find(123u);
    const auto* no = restored.find(7u);
    REQUIRE(yes != nullptr);
    REQUIRE(no != nullptr);
    CHECK(*yes);
    CHECK(!*no);
}

TEST_CASE("BinarySerializationTest.ReadsPreviousHashTableRecordType", "[BinarySerializationTest]") {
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
    REQUIRE(value != nullptr);
    CHECK(*value == "old value");
}

TEST_CASE("BinarySerializationTest.TextArrayRoundTripPreservesAllStringBytes", "[BinarySerializationTest]") {
    Array<string> original{"", "line one\nline two", string("a\0b", 3), string(5000, 'x')};
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadText(file);
    CHECK(restored.size() == 4u);
    CHECK(restored.get(0) == "");
    CHECK(restored.get(1) == "line one\nline two");
    CHECK(restored.get(2) == string("a\0b", 3));
    CHECK(restored.get(3) == string(5000, 'x'));
}

TEST_CASE("BinarySerializationTest.TextSinglyLinkedListRoundTripPreservesOrder", "[BinarySerializationTest]") {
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
    CHECK(forwardValues(restored) == (vector<string>{"first", "", "last"}));
}

TEST_CASE("BinarySerializationTest.TextDoublyLinkedListRoundTripPreservesBothLinks", "[BinarySerializationTest]") {
    DoublyLinkedList<string> original;
    original.addBack("first");
    original.addBack("last");
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    DoublyLinkedList<string> restored;
    restored.addBack("stale");
    restored.loadText(file);
    CHECK(forwardValues(restored) == (vector<string>{"first", "last"}));
    REQUIRE(restored.getTail() != nullptr);
    CHECK(restored.getTail()->prev == restored.getHead());
}

TEST_CASE("BinarySerializationTest.TextStackRoundTripPreservesPopOrder", "[BinarySerializationTest]") {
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
    CHECK(restored.pop() == "top");
    CHECK(restored.pop() == "middle");
    CHECK(restored.pop() == "bottom");
    CHECK(restored.isEmpty());
}

TEST_CASE("BinarySerializationTest.TextQueueRoundTripPreservesPopOrder", "[BinarySerializationTest]") {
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
    CHECK(restored.pop() == "first");
    CHECK(restored.pop() == "middle");
    CHECK(restored.pop() == "last");
    CHECK(restored.isEmpty());
}

TEST_CASE("BinarySerializationTest.TextTreeRoundTripPreservesSignedValuesAndLevelOrder", "[BinarySerializationTest]") {
    CompleteBinaryTree original;
    for (int value : {-42, 0, 12345, -1, 0}) original.insert(value);
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    CompleteBinaryTree restored;
    restored.insert(99);
    restored.loadText(file);
    CHECK(restored.getValuesBFS() == (vector<int>{-42, 0, 12345, -1, 0}));
    CHECK(restored.isComplete());
}

TEST_CASE("BinarySerializationTest.TextHashTableRoundTripPreservesCollidingEntries", "[BinarySerializationTest]") {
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
    CHECK(restored.size() == 12u);
    CHECK(restored.capacity() == original.capacity());
    CHECK(restored.find("stale") == nullptr);
    const auto* first = restored.find("");
    const auto* second = restored.find("second");
    REQUIRE(first != nullptr);
    REQUIRE(second != nullptr);
    CHECK(*first == "empty key");
    CHECK(*second == "");
}

TEST_CASE("BinarySerializationTest.TextRejectsTruncationWithoutReplacingData", "[BinarySerializationTest]") {
    Array<string> original{"first", "second"};
    ostringstream file(ios::out);
    original.saveText(file);
    auto bytes = file.str();
    bytes.resize(bytes.size() - 3);
    istringstream input(bytes, ios::in);

    Array<string> restored{"keep me"};
    CHECK_THROWS_AS(restored.loadText(input), runtime_error);
    CHECK(restored.size() == 1u);
    CHECK(restored.get(0) == "keep me");
}
