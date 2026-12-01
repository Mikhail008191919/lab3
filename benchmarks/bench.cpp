#include "array.h"
#include "doubly_list.h"
#include "hash.h"
#include "queue.h"
#include "singly_list.h"
#include "stack.h"
#include "tree.h"
#include <benchmark/benchmark.h>

static std::vector<std::string> stringKeys(int n) {
    std::vector<std::string> keys;
    for (int i = 0; i < n; ++i)
        keys.push_back(std::to_string(i));
    return keys;
}
static void arrayPush(benchmark::State &state) {
    const auto keys = stringKeys(static_cast<int>(state.range(0)));
    for (auto _ : state) {
        StringArray a;
        for (int i = 0; i < state.range(0); ++i)
            a.pushBack(keys[i]);
        benchmark::DoNotOptimize(a.length());
    }
}
template <class L> static void listPushPop(benchmark::State &state) {
    const auto keys = stringKeys(static_cast<int>(state.range(0)));
    for (auto _ : state) {
        L a;
        for (int i = 0; i < state.range(0); ++i)
            a.pushBack(keys[i]);
        for (int i = 0; i < state.range(0); ++i)
            benchmark::DoNotOptimize(a.popBack());
    }
}
template <class T> static void pushPop(benchmark::State &state) {
    const auto keys = stringKeys(static_cast<int>(state.range(0)));
    for (auto _ : state) {
        T a;
        std::string value;
        for (int i = 0; i < state.range(0); ++i)
            a.push(keys[i]);
        for (int i = 0; i < state.range(0); ++i) {
            a.pop(value);
            benchmark::DoNotOptimize(value);
        }
    }
}
template <class H> static void hashInsert(benchmark::State &state) {
    for (auto _ : state) {
        H a(static_cast<int>(state.range(0)) * 2 + 1);
        for (int i = 0; i < state.range(0); ++i)
            a.add(i);
        benchmark::DoNotOptimize(a.has(static_cast<int>(state.range(0)) - 1));
    }
}
static void treeInsert(benchmark::State &state) {
    for (auto _ : state) {
        Tree a;
        for (int i = 0; i < state.range(0); ++i)
            a.insert(i);
        benchmark::DoNotOptimize(a.search(-1));
    }
}
BENCHMARK(arrayPush)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(listPushPop, SinglyList)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(listPushPop, DoublyList)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(pushPop, StackDS)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(pushPop, QueueDS)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(hashInsert, ChainTable)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(hashInsert, Cuckoo)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK(treeInsert)->Arg(100)->Arg(1000)->Arg(10000);
template <class L> static void listPush(benchmark::State &state) {
    const auto keys = stringKeys(static_cast<int>(state.range(0)));
    for (auto _ : state) {
        L a;
        for (int i = 0; i < state.range(0); ++i)
            a.pushBack(keys[i]);
        benchmark::DoNotOptimize(a);
    }
}
template <class L> static void listPop(benchmark::State &state) {
    const auto keys = stringKeys(static_cast<int>(state.range(0)));
    for (auto _ : state) {
        state.PauseTiming();
        L a;
        for (int i = 0; i < state.range(0); ++i)
            a.pushBack(keys[i]);
        state.ResumeTiming();
        for (int i = 0; i < state.range(0); ++i)
            benchmark::DoNotOptimize(a.popBack());
    }
}
static void arrayInsertFront(benchmark::State &state) {
    const auto keys = stringKeys(static_cast<int>(state.range(0)));
    for (auto _ : state) {
        StringArray a;
        for (int i = 0; i < state.range(0); ++i)
            a.insert(0, keys[i]);
        benchmark::DoNotOptimize(a);
    }
}
template <class H> static void hashSearch(benchmark::State &state) {
    H a(static_cast<int>(state.range(0)) * 2 + 1);
    for (int i = 0; i < state.range(0); ++i)
        a.add(i);
    for (auto _ : state)
        for (int i = 0; i < state.range(0); ++i) {
            benchmark::DoNotOptimize(a.has(i));
            benchmark::DoNotOptimize(a.has(-i - 1));
        }
}
static void treeSearch(benchmark::State &state) {
    Tree a;
    for (int i = 0; i < state.range(0); ++i)
        a.insert(i);
    for (auto _ : state) {
        benchmark::DoNotOptimize(a.search(static_cast<int>(state.range(0)) - 1));
        benchmark::DoNotOptimize(a.search(-1));
    }
}
BENCHMARK_TEMPLATE(listPush, SinglyList)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(listPush, DoublyList)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(listPop, SinglyList)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(listPop, DoublyList)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK(arrayInsertFront)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(hashSearch, ChainTable)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_TEMPLATE(hashSearch, Cuckoo)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK(treeSearch)->Arg(100)->Arg(1000)->Arg(10000);
BENCHMARK_MAIN();
