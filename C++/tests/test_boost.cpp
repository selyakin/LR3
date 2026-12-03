#include "adt/array.h"
#include "adt/dll.h"
#include "adt/hash_table.h"
#include "adt/queue.h"
#include "adt/sll.h"
#include "adt/stack.h"
#include "adt/tree.h"

#include <boost/test/unit_test.hpp>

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

BOOST_AUTO_TEST_SUITE(ArrayTest)

BOOST_AUTO_TEST_CASE(InsertsRemovesAndReplacesAcrossCapacityChanges) {
    Array<string> array;
    array.push("10");
    array.push(array.get(0));
    array.insert(1, "20");
    array.insert(array.size(), "30");
    array.remove(2);
    array.replace(0, "40");
    array.reserve(100);
    array.reserve(10);

    BOOST_REQUIRE(array.size() == 3u);
    BOOST_CHECK(array.get(0) == "40");
    BOOST_CHECK(array.get(1) == "20");
    BOOST_CHECK(array.get(2) == "30");
}

BOOST_AUTO_TEST_CASE(CopiesMovesAndProvidesConstAndMutableIterators) {
    Array<string> emptyStrings(2);
    BOOST_CHECK(emptyStrings.get(0) == "");
    BOOST_CHECK(emptyStrings.get(1) == "");

    Array<string> original{"3", "1", "2"};
    std::sort(original.begin(), original.end());
    const Array<string> copy = original;
    BOOST_CHECK(vector<string>(copy.begin(), copy.end()) == (vector<string>{"1", "2", "3"}));
    BOOST_CHECK(copy.get(1) == "2");

    emptyStrings = std::move(original);
    BOOST_CHECK(original.size() == 0u);
    BOOST_CHECK(emptyStrings.size() == 3u);
    emptyStrings.replace(0, "9");
    BOOST_CHECK(copy.get(0) == "1");
}

BOOST_AUTO_TEST_CASE(RejectsInvalidIndexesAndPrintsContents) {
    Array<string> array;
    BOOST_CHECK(array.begin() == array.end());
    BOOST_CHECK(std::as_const(array).begin() == std::as_const(array).end());
    BOOST_CHECK_THROW(array.insert(1, "x"), out_of_range);
    BOOST_CHECK_THROW(array.get(0), out_of_range);
    BOOST_CHECK_THROW(std::as_const(array).get(0), out_of_range);
    BOOST_CHECK_THROW(array.remove(0), out_of_range);
    BOOST_CHECK_THROW(array.replace(0, "x"), out_of_range);

    array.push("one");
    ostringstream text;
    array.print(text);
    BOOST_CHECK(text.str() == "Array: \narray[0] = one\n");
}

BOOST_AUTO_TEST_CASE(AcceptsAnAliasedValueDuringInsertion) {
    Array<string> array{"first", "second"};
    array.insert(0, array.get(1));
    BOOST_REQUIRE(array.size() == 3u);
    BOOST_CHECK(array.get(0) == "second");
    BOOST_CHECK(array.get(1) == "first");
    BOOST_CHECK(array.get(2) == "second");
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(SinglyLinkedListTest)

BOOST_AUTO_TEST_CASE(InsertsAndRemovesAroundNodes) {
    SinglyLinkedList<string> list;
    list.addBack("2");
    list.addPre(list.getHead(), "1");
    list.addPost(list.find("2"), "4");
    list.addPre(list.find("4"), "3");
    BOOST_CHECK(forwardValues(list) == (vector<string>{"1", "2", "3", "4"}));

    list.removePre(list.find("4"));
    list.removePre(list.find("2"));
    list.removePost(list.find("2"));
    BOOST_REQUIRE(forwardValues(list) == (vector<string>{"2"}));
    list.removePre(list.getHead());
    list.removePost(list.getHead());
    list.removeBack();
    BOOST_CHECK(list.isEmpty());
    list.addBack("5");
    BOOST_CHECK(forwardValues(list) == (vector<string>{"5"}));
}

BOOST_AUTO_TEST_CASE(RemovesRepeatedValuesAndOwnsItsCopies) {
    SinglyLinkedList<string> list;
    list.removeFront();
    list.removeBack();
    list.addPost(nullptr, "1");
    list.addPre(nullptr, "1");
    list.removePost(nullptr);
    list.removePre(nullptr);
    BOOST_CHECK(list.isEmpty());

    for (const char* value : {"1", "1", "2", "1", "3", "1"}) list.addBack(value);
    list.removeByValue(list.getHead()->value);
    list.removeByValue("7");
    BOOST_CHECK(!(list.contain("1")));
    BOOST_CHECK(list.contain("2"));
    BOOST_CHECK(forwardValues(list) == (vector<string>{"2", "3"}));

    SinglyLinkedList<string> copy = list;
    copy.removeBack();
    BOOST_CHECK(forwardValues(copy) == (vector<string>{"2"}));
    BOOST_CHECK(forwardValues(list) == (vector<string>{"2", "3"}));
    copy = std::move(list);
    BOOST_CHECK(list.isEmpty());
    ostringstream text;
    copy.print(text);
    BOOST_CHECK(text.str() == "SLL: 2 3 \n");
    copy.clear();
    BOOST_CHECK(copy.isEmpty());
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(DoublyLinkedListTest)

BOOST_AUTO_TEST_CASE(PreservesLinksWhenEditingAtBothEndsAndInTheMiddle) {
    DoublyLinkedList<string> list;
    list.addFront("2");
    list.addPre(list.getHead(), "1");
    list.addPost(list.getTail(), "4");
    list.addPre(list.getTail(), "3");
    BOOST_CHECK(forwardValues(list) == (vector<string>{"1", "2", "3", "4"}));

    vector<string> backward;
    for (auto node = std::as_const(list).getTail(); node; node = node->prev) {
        backward.push_back(node->value);
    }
    BOOST_CHECK(backward == (vector<string>{"4", "3", "2", "1"}));

    list.removePre(list.find("3"));
    list.removePost(list.find("3"));
    list.removeFront();
    BOOST_REQUIRE(list.getHead() != nullptr);
    BOOST_CHECK(list.getHead() == list.getTail());
    BOOST_CHECK(list.getHead()->value == "3");
    BOOST_CHECK(list.getHead()->prev == nullptr);
    BOOST_CHECK(list.getHead()->next == nullptr);
    list.removeBack();
    BOOST_CHECK(list.isEmpty());
    BOOST_CHECK(list.getTail() == nullptr);
}

BOOST_AUTO_TEST_CASE(HandlesEmptyOperationsAndCopiesWithoutAliasing) {
    DoublyLinkedList<string> list;
    list.removeFront();
    list.removeBack();
    list.addPre(nullptr, "1");
    list.addPost(nullptr, "1");
    list.removePre(nullptr);
    list.removePost(nullptr);
    list.removeByValue("1");
    BOOST_CHECK(list.isEmpty());

    for (const char* value : {"1", "1", "2", "1", "3", "1"}) list.addBack(value);
    list.removeByValue(list.getHead()->value);
    BOOST_CHECK(!(list.contain("1")));
    BOOST_CHECK(list.contain("3"));

    DoublyLinkedList<string> copy;
    copy = list;
    list.clear();
    BOOST_CHECK(list.isEmpty());
    DoublyLinkedList<string> moved = std::move(copy);
    BOOST_CHECK(copy.isEmpty());
    BOOST_CHECK(forwardValues(moved) == (vector<string>{"2", "3"}));
    ostringstream text;
    moved.print(text);
    BOOST_CHECK(text.str() == "DLL: 2 3 \n");
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(StackTest)

BOOST_AUTO_TEST_CASE(RemovesNewestItemFirstAndRejectsEmptyAccess) {
    Stack<string> stack;
    BOOST_CHECK(stack.isEmpty());
    BOOST_CHECK_THROW(stack.pop(), out_of_range);
    BOOST_CHECK_THROW(stack.top(), out_of_range);
    stack.push("a");
    stack.push("b");
    BOOST_CHECK(stack.top() == "b");

    ostringstream text;
    stack.print(text);
    BOOST_CHECK(text.str() == "Stack: b a \n");
    BOOST_CHECK(stack.pop() == "b");
    BOOST_CHECK(stack.pop() == "a");
    stack.push("c");
    stack.clear();
    BOOST_CHECK(stack.isEmpty());
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(QueueTest)

BOOST_AUTO_TEST_CASE(RemovesOldestItemFirstAndSupportsRefill) {
    Queue<string> queue;
    BOOST_CHECK(queue.isEmpty());
    BOOST_CHECK_THROW(queue.pop(), out_of_range);
    BOOST_CHECK_THROW(queue.front(), out_of_range);
    queue.push("first");
    queue.push("second");
    BOOST_CHECK(queue.front() == "first");

    ostringstream text;
    queue.print(text);
    BOOST_CHECK(text.str() == "Queue: first second \n");
    BOOST_CHECK(queue.pop() == "first");
    BOOST_CHECK(queue.pop() == "second");
    queue.push("third");
    BOOST_CHECK(queue.front() == "third");
    queue.clear();
    BOOST_CHECK(queue.isEmpty());
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(SequenceTest)

BOOST_AUTO_TEST_CASE(PreservesEmptyStringsAsElements) {
    Array<string> array;
    array.push("");
    BOOST_CHECK(array.size() == 1u);
    BOOST_CHECK(array.get(0).empty());

    Stack<string> stack;
    stack.push("");
    BOOST_CHECK(!(stack.isEmpty()));
    BOOST_CHECK(stack.pop().empty());

    Queue<string> queue;
    queue.push("");
    BOOST_CHECK(!(queue.isEmpty()));
    BOOST_CHECK(queue.pop().empty());
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(CompleteBinaryTreeTest)

BOOST_AUTO_TEST_CASE(InsertsInLevelOrderAndFindsValues) {
    CompleteBinaryTree tree;
    BOOST_CHECK(tree.isEmpty());
    BOOST_CHECK(tree.isComplete());
    BOOST_CHECK(!(tree.contains(10)));
    BOOST_CHECK(tree.getValuesBFS().empty());
    ostringstream empty;
    tree.print(empty);
    BOOST_CHECK(empty.str() == "Tree is empty\n");

    for (int value : {10, -20, 0, 40}) {
        tree.insert(value);
        BOOST_CHECK(tree.isComplete());
    }
    BOOST_CHECK(tree.size() == 4u);
    BOOST_CHECK(tree.getValuesBFS() == (vector<int>{10, -20, 0, 40}));
    BOOST_CHECK(tree.contains(40));
    BOOST_CHECK(tree.contains(0));
    BOOST_CHECK(!(tree.contains(-1)));

    ostringstream text;
    tree.print(text);
    BOOST_CHECK(text.str() == "Tree (BFS): 10 -20 0 40 \n");
}

BOOST_AUTO_TEST_CASE(SupportsIndependentCopiesAndCanBeReusedAfterMove) {
    CompleteBinaryTree original;
    for (int i = 0; i < 128; ++i) original.insert(i);

    CompleteBinaryTree copy;
    copy = original;
    CompleteBinaryTree moved(std::move(original));
    BOOST_CHECK(original.isEmpty());
    BOOST_CHECK(original.size() == 0u);
    BOOST_CHECK(moved.size() == 128u);
    moved.clear();

    auto values = copy.getValuesBFS();
    BOOST_REQUIRE(values.size() == 128u);
    for (int i = 0; i < 128; ++i) BOOST_CHECK(values.at(i) == i);
    original.insert(1000);
    BOOST_CHECK(original.getValuesBFS() == (vector<int>{1000}));
}

BOOST_AUTO_TEST_SUITE_END()

static size_t constantHash(const string&) { return 0; }

BOOST_AUTO_TEST_SUITE(HashTableTest)

BOOST_AUTO_TEST_CASE(UpdatesAndRemovesCollidingKeys) {
    HashTable<string, string, decltype(&constantHash)> table(constantHash);
    BOOST_CHECK(table.find("missing") == nullptr);
    BOOST_CHECK(!(table.remove("missing")));
    BOOST_CHECK(table.put("first", "one"));
    BOOST_CHECK(table.put("second", ""));
    BOOST_CHECK(!(table.put("first", "updated")));
    const auto* value = table.find("first");
    BOOST_REQUIRE(value != nullptr);
    BOOST_CHECK(*value == "updated");
    const auto* emptyValue = table.find("second");
    BOOST_REQUIRE(emptyValue != nullptr);
    BOOST_CHECK(emptyValue->empty());
    BOOST_CHECK(table.remove("first"));
    BOOST_CHECK(table.remove("second"));
    BOOST_CHECK(table.find("first") == nullptr);
    BOOST_CHECK(table.size() == 0u);
}

BOOST_AUTO_TEST_CASE(RetainsCollidingEntriesDuringGrowth) {
    HashTable<string, string, decltype(&constantHash)> table(constantHash);
    const auto capacity = table.capacity();
    for (int i = 0; i < 100; ++i) BOOST_REQUIRE(table.put(std::to_string(i), std::to_string(i)));

    BOOST_CHECK(table.capacity() > capacity);
    BOOST_CHECK(table.size() == 100u);
    for (int i = 0; i < 100; ++i) {
        const auto* value = table.find(std::to_string(i));
        BOOST_REQUIRE(value != nullptr);
        BOOST_CHECK(*value == std::to_string(i));
    }
}

BOOST_AUTO_TEST_CASE(LooksUpKeysWithTheDefaultHash) {
    HashTable<> table;
    for (int i = 0; i < 300; ++i) BOOST_REQUIRE(table.put(std::to_string(i), std::to_string(i * 2)));
    for (int i = 0; i < 300; ++i) {
        const auto* value = table.find(std::to_string(i));
        BOOST_REQUIRE(value != nullptr);
        BOOST_CHECK(*value == std::to_string(i * 2));
    }
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(BinarySerializationTest)

BOOST_AUTO_TEST_CASE(ArrayRoundTripPreservesAllStringBytes) {
    Array<string> original{"", "line one\nline two", string("a\0b", 3), string(5000, 'x')};
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadBinary(file);
    BOOST_CHECK(restored.size() == 4u);
    BOOST_CHECK(restored.get(0) == "");
    BOOST_CHECK(restored.get(1) == "line one\nline two");
    BOOST_CHECK(restored.get(2) == string("a\0b", 3));
    BOOST_CHECK(restored.get(3) == string(5000, 'x'));
}

BOOST_AUTO_TEST_CASE(SinglyLinkedListRoundTripPreservesOrder) {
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
    BOOST_CHECK(forwardValues(restored) == (vector<string>{"first", "", "last"}));
}

BOOST_AUTO_TEST_CASE(DoublyLinkedListRoundTripPreservesBothLinks) {
    DoublyLinkedList<string> original;
    original.addBack("first");
    original.addBack("last");
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    DoublyLinkedList<string> restored;
    restored.addBack("stale");
    restored.loadBinary(file);
    BOOST_CHECK(forwardValues(restored) == (vector<string>{"first", "last"}));
    BOOST_REQUIRE(restored.getTail() != nullptr);
    BOOST_CHECK(restored.getTail()->prev == restored.getHead());
}

BOOST_AUTO_TEST_CASE(StackRoundTripPreservesPopOrder) {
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
    BOOST_CHECK(restored.pop() == "top");
    BOOST_CHECK(restored.pop() == "middle");
    BOOST_CHECK(restored.pop() == "bottom");
    BOOST_CHECK(restored.isEmpty());
}

BOOST_AUTO_TEST_CASE(QueueRoundTripPreservesPopOrder) {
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
    BOOST_CHECK(restored.pop() == "first");
    BOOST_CHECK(restored.pop() == "middle");
    BOOST_CHECK(restored.pop() == "last");
    BOOST_CHECK(restored.isEmpty());
}

BOOST_AUTO_TEST_CASE(TreeRoundTripPreservesSignedValuesAndLevelOrder) {
    CompleteBinaryTree original;
    for (int value : {-42, 0, 12345, -1, 0}) original.insert(value);
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    CompleteBinaryTree restored;
    restored.insert(99);
    restored.loadBinary(file);
    BOOST_CHECK(restored.getValuesBFS() == (vector<int>{-42, 0, 12345, -1, 0}));
    BOOST_CHECK(restored.isComplete());
}

BOOST_AUTO_TEST_CASE(HashTableRoundTripPreservesCollidingEntries) {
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
    BOOST_CHECK(restored.size() == 12u);
    BOOST_CHECK(restored.capacity() == original.capacity());
    BOOST_CHECK(restored.find("stale") == nullptr);
    const auto* first = restored.find("");
    const auto* second = restored.find("second");
    BOOST_REQUIRE(first != nullptr);
    BOOST_REQUIRE(second != nullptr);
    BOOST_CHECK(*first == "empty key");
    BOOST_CHECK(*second == "");
}

BOOST_AUTO_TEST_CASE(EmptyRecordReplacesExistingData) {
    Array<string> empty;
    stringstream file(ios::in | ios::out | ios::binary);
    empty.saveBinary(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadBinary(file);
    BOOST_CHECK(restored.size() == 0u);
}

BOOST_AUTO_TEST_CASE(RejectsTruncationWithoutReplacingData) {
    Array<string> original{"first", "second"};
    ostringstream file(ios::out | ios::binary);
    original.saveBinary(file);
    auto bytes = file.str();
    bytes.pop_back();
    istringstream input(bytes, ios::in | ios::binary);

    Array<string> restored{"keep me"};
    BOOST_CHECK_THROW(restored.loadBinary(input), runtime_error);
    BOOST_CHECK(restored.size() == 1u);
    BOOST_CHECK(restored.get(0) == "keep me");
}

BOOST_AUTO_TEST_CASE(RejectsWrongTypeOrVersionWithoutReplacingData) {
    Queue<string> source;
    source.push("new value");
    ostringstream file(ios::out | ios::binary);
    source.saveBinary(file);

    Stack<string> stack;
    stack.push("old stack value");
    istringstream wrongType(file.str(), ios::in | ios::binary);
    BOOST_CHECK_THROW(stack.loadBinary(wrongType), runtime_error);
    BOOST_CHECK(stack.top() == "old stack value");

    Queue<string> queue;
    queue.push("old queue value");
    auto bytes = file.str();
    bytes[4] = 99;
    istringstream wrongVersion(bytes, ios::in | ios::binary);
    BOOST_CHECK_THROW(queue.loadBinary(wrongVersion), runtime_error);
    BOOST_CHECK(queue.front() == "old queue value");
}

BOOST_AUTO_TEST_CASE(RejectsTruncatedHashEntryWithoutReplacingData) {
    HashTable<string, string, decltype(&constantHash)> source(constantHash);
    source.put("test", "new value");
    ostringstream file(ios::out | ios::binary);
    source.saveBinary(file);
    auto bytes = file.str();
    bytes.pop_back();
    istringstream input(bytes, ios::in | ios::binary);

    HashTable<string, string, decltype(&constantHash)> restored(constantHash);
    restored.put("test", "old value");
    BOOST_CHECK_THROW(restored.loadBinary(input), runtime_error);
    const auto* value = restored.find("test");
    BOOST_REQUIRE(value != nullptr);
    BOOST_CHECK(*value == "old value");
}

BOOST_AUTO_TEST_CASE(TypedArrayRoundTripAndMismatchedTypeRejection) {
    Array<int> original{-42, 0, 12345};
    ostringstream file(ios::out | ios::binary);
    original.saveBinary(file);

    istringstream input(file.str(), ios::in | ios::binary);
    Array<int> restored;
    restored.loadBinary(input);
    BOOST_CHECK(restored.size() == 3u);
    BOOST_CHECK(restored.get(0) == -42);
    BOOST_CHECK(restored.get(2) == 12345);

    istringstream wrongType(file.str(), ios::in | ios::binary);
    Array<unsigned int> differentArray{7u};
    BOOST_CHECK_THROW(differentArray.loadBinary(wrongType), runtime_error);
    BOOST_CHECK(differentArray.get(0) == 7u);
}

BOOST_AUTO_TEST_CASE(TypedStackAndQueueRoundTrip) {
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
    BOOST_CHECK(stack.pop());
    BOOST_CHECK(!stack.pop());
    BOOST_CHECK(stack.isEmpty());
    BOOST_CHECK(queue.pop() == 'x');
    BOOST_CHECK(queue.pop() == '\0');
    BOOST_CHECK(queue.isEmpty());
}

BOOST_AUTO_TEST_CASE(HashTableRoundTripSupportsNonStringTypes) {
    HashTable<unsigned int, bool> original;
    original.put(123u, true);
    original.put(7u, false);
    stringstream file(ios::in | ios::out | ios::binary);
    original.saveBinary(file);
    file.seekg(0);

    HashTable<unsigned int, bool> restored;
    restored.loadBinary(file);
    BOOST_CHECK(restored.size() == 2u);
    const auto* yes = restored.find(123u);
    const auto* no = restored.find(7u);
    BOOST_REQUIRE(yes != nullptr);
    BOOST_REQUIRE(no != nullptr);
    BOOST_CHECK(*yes);
    BOOST_CHECK(!*no);
}

BOOST_AUTO_TEST_CASE(ReadsPreviousHashTableRecordType) {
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
    BOOST_REQUIRE(value != nullptr);
    BOOST_CHECK(*value == "old value");
}

BOOST_AUTO_TEST_CASE(TextArrayRoundTripPreservesAllStringBytes) {
    Array<string> original{"", "line one\nline two", string("a\0b", 3), string(5000, 'x')};
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    Array<string> restored{"stale"};
    restored.loadText(file);
    BOOST_CHECK(restored.size() == 4u);
    BOOST_CHECK(restored.get(0) == "");
    BOOST_CHECK(restored.get(1) == "line one\nline two");
    BOOST_CHECK(restored.get(2) == string("a\0b", 3));
    BOOST_CHECK(restored.get(3) == string(5000, 'x'));
}

BOOST_AUTO_TEST_CASE(TextSinglyLinkedListRoundTripPreservesOrder) {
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
    BOOST_CHECK(forwardValues(restored) == (vector<string>{"first", "", "last"}));
}

BOOST_AUTO_TEST_CASE(TextDoublyLinkedListRoundTripPreservesBothLinks) {
    DoublyLinkedList<string> original;
    original.addBack("first");
    original.addBack("last");
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    DoublyLinkedList<string> restored;
    restored.addBack("stale");
    restored.loadText(file);
    BOOST_CHECK(forwardValues(restored) == (vector<string>{"first", "last"}));
    BOOST_REQUIRE(restored.getTail() != nullptr);
    BOOST_CHECK(restored.getTail()->prev == restored.getHead());
}

BOOST_AUTO_TEST_CASE(TextStackRoundTripPreservesPopOrder) {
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
    BOOST_CHECK(restored.pop() == "top");
    BOOST_CHECK(restored.pop() == "middle");
    BOOST_CHECK(restored.pop() == "bottom");
    BOOST_CHECK(restored.isEmpty());
}

BOOST_AUTO_TEST_CASE(TextQueueRoundTripPreservesPopOrder) {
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
    BOOST_CHECK(restored.pop() == "first");
    BOOST_CHECK(restored.pop() == "middle");
    BOOST_CHECK(restored.pop() == "last");
    BOOST_CHECK(restored.isEmpty());
}

BOOST_AUTO_TEST_CASE(TextTreeRoundTripPreservesSignedValuesAndLevelOrder) {
    CompleteBinaryTree original;
    for (int value : {-42, 0, 12345, -1, 0}) original.insert(value);
    stringstream file(ios::in | ios::out);
    original.saveText(file);
    file.seekg(0);

    CompleteBinaryTree restored;
    restored.insert(99);
    restored.loadText(file);
    BOOST_CHECK(restored.getValuesBFS() == (vector<int>{-42, 0, 12345, -1, 0}));
    BOOST_CHECK(restored.isComplete());
}

BOOST_AUTO_TEST_CASE(TextHashTableRoundTripPreservesCollidingEntries) {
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
    BOOST_CHECK(restored.size() == 12u);
    BOOST_CHECK(restored.capacity() == original.capacity());
    BOOST_CHECK(restored.find("stale") == nullptr);
    const auto* first = restored.find("");
    const auto* second = restored.find("second");
    BOOST_REQUIRE(first != nullptr);
    BOOST_REQUIRE(second != nullptr);
    BOOST_CHECK(*first == "empty key");
    BOOST_CHECK(*second == "");
}

BOOST_AUTO_TEST_CASE(TextRejectsTruncationWithoutReplacingData) {
    Array<string> original{"first", "second"};
    ostringstream file(ios::out);
    original.saveText(file);
    auto bytes = file.str();
    bytes.resize(bytes.size() - 3);
    istringstream input(bytes, ios::in);

    Array<string> restored{"keep me"};
    BOOST_CHECK_THROW(restored.loadText(input), runtime_error);
    BOOST_CHECK(restored.size() == 1u);
    BOOST_CHECK(restored.get(0) == "keep me");
}

BOOST_AUTO_TEST_SUITE_END()
