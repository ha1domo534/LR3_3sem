// Бенчмарки основных операций (Google Benchmark).
// Запуск: ./ds_bench --benchmark_format=console
#include "ds/array.h"
#include "ds/complete_binary_tree.h"
#include "ds/doubly_list.h"
#include "ds/hash_table.h"
#include "ds/queue.h"
#include "ds/singly_list.h"
#include "ds/stack.h"

#include <benchmark/benchmark.h>

#include <sstream>
#include <string>
#include <vector>

namespace {

std::vector<std::string> makeKeys(std::size_t n) {
    std::vector<std::string> keys;
    keys.reserve(n);
    for (std::size_t i = 0; i < n; i++) keys.push_back("key" + std::to_string(i * 7919));
    return keys;
}

void BM_ArrayPushBack(benchmark::State& state) {
    const auto keys = makeKeys(static_cast<std::size_t>(state.range(0)));
    for (auto _ : state) {
        ds::Array a;
        for (const auto& k : keys) a.pushBack(k);
        benchmark::DoNotOptimize(a.size());
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_ArrayPushBack)->RangeMultiplier(10)->Range(100, 100000)->Complexity(benchmark::oN);

void BM_ArrayInsertFront(benchmark::State& state) {
    for (auto _ : state) {
        ds::Array a;
        for (int i = 0; i < state.range(0); i++) a.insert(0, "x");
        benchmark::DoNotOptimize(a.size());
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_ArrayInsertFront)->RangeMultiplier(4)->Range(256, 16384)->Complexity(benchmark::oNSquared);

void BM_SinglyListPushBack(benchmark::State& state) {
    const auto keys = makeKeys(static_cast<std::size_t>(state.range(0)));
    for (auto _ : state) {
        ds::SinglyList l;
        for (const auto& k : keys) l.pushBack(k);
        benchmark::DoNotOptimize(l.size());
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_SinglyListPushBack)->RangeMultiplier(10)->Range(100, 100000)->Complexity(benchmark::oN);

void BM_DoublyListPopBack(benchmark::State& state) {
    for (auto _ : state) {
        state.PauseTiming();
        ds::DoublyList l;
        for (int i = 0; i < state.range(0); i++) l.pushBack("v");
        state.ResumeTiming();
        while (!l.empty()) benchmark::DoNotOptimize(l.popBack());
    }
}
BENCHMARK(BM_DoublyListPopBack)->Arg(10000);

void BM_StackPushPop(benchmark::State& state) {
    ds::Stack s;
    for (auto _ : state) {
        s.push("value");
        benchmark::DoNotOptimize(s.pop());
    }
}
BENCHMARK(BM_StackPushPop);

void BM_QueuePushPop(benchmark::State& state) {
    ds::Queue q;
    for (auto _ : state) {
        q.push("value");
        benchmark::DoNotOptimize(q.pop());
    }
}
BENCHMARK(BM_QueuePushPop);

void BM_HashTablePut(benchmark::State& state) {
    const auto keys = makeKeys(static_cast<std::size_t>(state.range(0)));
    for (auto _ : state) {
        ds::HashTable t;
        for (const auto& k : keys) t.put(k, k);
        benchmark::DoNotOptimize(t.size());
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_HashTablePut)->RangeMultiplier(10)->Range(100, 100000)->Complexity(benchmark::oN);

void BM_HashTableGet(benchmark::State& state) {
    const auto keys = makeKeys(static_cast<std::size_t>(state.range(0)));
    ds::HashTable t;
    for (const auto& k : keys) t.put(k, k);
    std::size_t i = 0;
    for (auto _ : state) {
        benchmark::DoNotOptimize(t.get(keys[i++ % keys.size()]));
    }
}
BENCHMARK(BM_HashTableGet)->Arg(1000)->Arg(100000);

void BM_TreeInsert(benchmark::State& state) {
    const auto keys = makeKeys(static_cast<std::size_t>(state.range(0)));
    for (auto _ : state) {
        ds::CompleteBinaryTree t;
        for (const auto& k : keys) t.insert(k);
        benchmark::DoNotOptimize(t.size());
    }
    state.SetComplexityN(state.range(0));
}
BENCHMARK(BM_TreeInsert)->RangeMultiplier(10)->Range(100, 100000)->Complexity(benchmark::oNLogN);

void BM_SerializeArray(benchmark::State& state) {
    const auto keys = makeKeys(static_cast<std::size_t>(state.range(0)));
    ds::Array a;
    for (const auto& k : keys) a.pushBack(k);
    for (auto _ : state) {
        std::stringstream buffer;
        a.save(buffer);
        ds::Array b;
        b.load(buffer);
        benchmark::DoNotOptimize(b.size());
    }
    state.SetBytesProcessed(state.iterations() * state.range(0) * 16);
}
BENCHMARK(BM_SerializeArray)->Arg(1000)->Arg(100000);

}  // namespace
