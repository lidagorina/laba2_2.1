#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/catch_test_macros.hpp>
#include "array.h"
#include "hash.h"
#include "stack.h"
#include "tree.h"

TEST_CASE("Benchmarks", "[!benchmark]") {
    BENCHMARK("Array push 1000") {
        Array a;
        for (int i = 0; i < 1000; i++) a.push("x");
        return a.getSize();
    };
    BENCHMARK("Hash set 1000") {
        Hash h;
        for (int i = 0; i < 1000; i++) h.set(to_string(i), "x");
        return h.getSize();
    };
    BENCHMARK("Stack push/pop 1000") {
        Stack s;
        for (int i = 0; i < 1000; i++) s.push("x");
        for (int i = 0; i < 1000; i++) s.pop();
        return s.isEmpty();
    };
    BENCHMARK("Tree insert 100") {
        Tree t;
        for (int i = 0; i < 100; i++) t.insert(to_string(i));
        return t.isComplete();
    };
}
