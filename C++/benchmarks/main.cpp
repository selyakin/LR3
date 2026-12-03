#include "adt/adt.h"

#include <benchmark/benchmark.h>

#include <algorithm>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

using namespace std;

static vector<string> makeKeys(int64_t count, const string& prefix = "") {
    vector<string> keys;
    keys.reserve(static_cast<size_t>(count));
    for (int64_t i = 0; i < count; ++i) keys.push_back(prefix + std::to_string(i));
    mt19937 generator(42);
    std::shuffle(keys.begin(), keys.end(), generator);
    return keys;
}

static void BM_ArrayFill(benchmark::State& state) {
    const auto keys = makeKeys(state.range(0));
    for (auto _ : state) {
        Array<string> array;
        for (const auto& key : keys) array.push(key);
        benchmark::DoNotOptimize(array);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

static void BM_SinglyLinkedListFill(benchmark::State& state) {
    const auto keys = makeKeys(state.range(0));
    for (auto _ : state) {
        SinglyLinkedList<string> list;
        for (const auto& key : keys) list.addBack(key);
        benchmark::DoNotOptimize(list);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

static void BM_DoublyLinkedListFill(benchmark::State& state) {
    const auto keys = makeKeys(state.range(0));
    for (auto _ : state) {
        DoublyLinkedList<string> list;
        for (const auto& key : keys) list.addBack(key);
        benchmark::DoNotOptimize(list);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

static void BM_TreeFill(benchmark::State& state) {
    const auto count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        CompleteBinaryTree tree;
        for (int i = 0; i < count; ++i) tree.insert(i);
        benchmark::DoNotOptimize(tree);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

static void BM_StackPushPop(benchmark::State& state) {
    const auto keys = makeKeys(state.range(0));
    for (auto _ : state) {
        Stack<string> stack;
        for (const auto& key : keys) stack.push(key);
        while (!stack.isEmpty()) {
            auto value = stack.pop();
            benchmark::DoNotOptimize(value);
        }
    }
    state.SetItemsProcessed(state.iterations() * state.range(0) * 2);
}

static void BM_QueuePushPop(benchmark::State& state) {
    const auto keys = makeKeys(state.range(0));
    for (auto _ : state) {
        Queue<string> queue;
        for (const auto& key : keys) queue.push(key);
        while (!queue.isEmpty()) {
            auto value = queue.pop();
            benchmark::DoNotOptimize(value);
        }
    }
    state.SetItemsProcessed(state.iterations() * state.range(0) * 2);
}

static void BM_HashTableInsert(benchmark::State& state) {
    const auto keys = makeKeys(state.range(0));
    for (auto _ : state) {
        HashTable<> table;
        for (const auto& key : keys) table.put(key, "value");
        benchmark::DoNotOptimize(table);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

static void BM_HashTableLookup(benchmark::State& state) {
    const auto keys = makeKeys(state.range(0));
    const auto queries = state.range(1) ? keys : makeKeys(state.range(0), "missing:");
    HashTable<> table;
    for (const auto& key : keys) table.put(key, "value");

    for (auto _ : state) {
        for (const auto& key : queries) {
            auto result = table.find(key);
            benchmark::DoNotOptimize(result);
        }
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

BENCHMARK(BM_ArrayFill)->Arg(1000)->Arg(10000)->Arg(100000);
BENCHMARK(BM_SinglyLinkedListFill)->Arg(1000)->Arg(10000)->Arg(100000);
BENCHMARK(BM_DoublyLinkedListFill)->Arg(1000)->Arg(10000)->Arg(100000);
BENCHMARK(BM_TreeFill)->Arg(1000)->Arg(10000)->Arg(100000);
BENCHMARK(BM_StackPushPop)->Arg(1000)->Arg(10000)->Arg(100000);
BENCHMARK(BM_QueuePushPop)->Arg(1000)->Arg(10000)->Arg(100000);
BENCHMARK(BM_HashTableInsert)->Arg(1000)->Arg(10000)->Arg(100000);

BENCHMARK(BM_HashTableLookup)
    ->ArgNames({"keys", "hit"})
    ->ArgsProduct({{1000, 10000, 100000}, {0, 1}});
