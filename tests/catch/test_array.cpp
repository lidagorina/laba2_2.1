#include <catch2/catch_test_macros.hpp>
#include "../helpers.h"
#include "array.h"

TEST_CASE("Array Push", "[array]") {
    Array a;
    a.push("a");
    REQUIRE(a.getSize() == 1);
    for (int i = 0; i < 9; i++) a.push("x");
    REQUIRE(a.getSize() == 10);
    REQUIRE(a.getCapacity() == 16);
    a.clear();
}

TEST_CASE("Array Insert", "[array]") {
    Array a;
    a.insert(0, "b");
    a.insert(0, "a");
    REQUIRE(a.toText() == "a b");
    a.insert(2, "c");
    REQUIRE(a.toText() == "a b c");
    REQUIRE(exitsWithError([&] { a.insert(5, "x"); }));
    a.clear();
}

TEST_CASE("Array Get", "[array]") {
    Array a;
    a.push("a");
    a.push("b");
    REQUIRE(a.get(0) == "a");
    REQUIRE(a.get(1) == "b");
    REQUIRE(exitsWithError([&] { a.get(2); }));
    a.clear();
}

TEST_CASE("Array Set", "[array]") {
    Array a;
    a.push("a");
    a.set(0, "z");
    REQUIRE(a.get(0) == "z");
    REQUIRE(a.getSize() == 1);
    REQUIRE(exitsWithError([&] { a.set(1, "x"); }));
    a.clear();
}

TEST_CASE("Array Delete", "[array]") {
    Array a;
    for (string v : {"a", "b", "c"}) a.push(v);
    REQUIRE(a.remove(1) == "b");
    REQUIRE(a.toText() == "a c");
    REQUIRE(exitsWithError([&] { a.remove(2); }));
    a.clear();
}

TEST_CASE("Array Print", "[array]") {
    Array a;
    REQUIRE(a.print() == "[] - красивый вывод");
    a.push("a");
    REQUIRE(a.print() == "[a] - красивый вывод");
    a.push("b");
    REQUIRE(a.print() == "[a, b] - красивый вывод");
    a.clear();
}

TEST_CASE("Array ToText", "[array]") {
    Array a;
    REQUIRE(a.toText() == "");
    a.push("a");
    REQUIRE(a.toText() == "a");
    a.push("b");
    REQUIRE(a.toText() == "a b");
    a.clear();
}

TEST_CASE("Array Free", "[array]") {
    Array a;
    a.push("a");
    a.clear();
    REQUIRE(a.getSize() == 0);
    REQUIRE(a.getCapacity() == 0);
    a.push("b");
    REQUIRE(a.get(0) == "b");
    a.clear();
}

TEST_CASE("Array Command", "[array]") {
    Array a;
    REQUIRE(a.command("MCREATE", {}) == "OK - создали");
    a.command("MPUSH", {"x"});
    a.command("MINSERT", {"0", "y"});
    a.command("MSET", {"1", "z"});
    REQUIRE(a.command("MGET", {"1"}) == "z");
    a.command("MDEL", {"0"});
    REQUIRE(a.command("MLEN", {}) == "1");
    REQUIRE(exitsWithError([&] { a.command("MFOO", {}); }));
    a.clear();
}
