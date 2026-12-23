#include <catch2/catch_test_macros.hpp>
#include "../helpers.h"
#include "stack.h"

TEST_CASE("Stack Push", "[stack]") {
    Stack s;
    s.push("a");
    REQUIRE(s.toText() == "a");
    s.push("b");
    REQUIRE_FALSE(s.isEmpty());
    REQUIRE(s.toText() == "b a");
    s.clear();
}

TEST_CASE("Stack Pop", "[stack]") {
    Stack s;
    s.push("a");
    s.push("b");
    REQUIRE(s.pop() == "b");
    REQUIRE(s.pop() == "a");
    REQUIRE(exitsWithError([&] { s.pop(); }));
}

TEST_CASE("Stack Print", "[stack]") {
    Stack s;
    REQUIRE(s.print() == "(пусто)");
    s.push("a");
    REQUIRE(s.print() == "вершина - a");
    s.push("b");
    REQUIRE(s.print() == "вершина - b | a");
    s.clear();
}

TEST_CASE("Stack ToText", "[stack]") {
    Stack s;
    REQUIRE(s.toText() == "");
    s.push("a");
    REQUIRE(s.toText() == "a");
    s.push("b");
    REQUIRE(s.toText() == "b a");
    s.clear();
}

TEST_CASE("Stack Free", "[stack]") {
    Stack s;
    s.clear();
    REQUIRE(s.isEmpty());
    s.push("a");
    s.push("b");
    s.clear();
    REQUIRE(s.isEmpty());
    REQUIRE(s.print() == "(пусто)");
}

TEST_CASE("Stack Command", "[stack]") {
    Stack s;
    REQUIRE(s.command("SPUSH", {"a"}) == "a");
    REQUIRE(s.command("SPOP", {}) == "a");
    REQUIRE(exitsWithError([&] { s.command("SFOO", {}); }));
}
