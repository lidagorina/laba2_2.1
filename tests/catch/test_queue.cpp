#include <catch2/catch_test_macros.hpp>
#include "../helpers.h"
#include "queue.h"

TEST_CASE("Queue Push", "[queue]") {
    Queue q;
    q.push("a");
    REQUIRE(q.toText() == "a");
    q.push("b");
    REQUIRE(q.print() == "начало - a | b - конец");
    REQUIRE(q.toText() == "a b");
    q.clear();
}

TEST_CASE("Queue Pop", "[queue]") {
    Queue q;
    q.push("a");
    q.push("b");
    REQUIRE(q.pop() == "a");
    REQUIRE(q.pop() == "b");
    REQUIRE(exitsWithError([&] { q.pop(); }));
}

TEST_CASE("Queue Print", "[queue]") {
    Queue q;
    REQUIRE(q.print() == "(пусто)");
    q.push("a");
    REQUIRE(q.print() == "начало - a - конец");
    q.push("b");
    REQUIRE(q.print() == "начало - a | b - конец");
    q.clear();
}

TEST_CASE("Queue ToText", "[queue]") {
    Queue q;
    REQUIRE(q.toText() == "");
    q.push("a");
    REQUIRE(q.toText() == "a");
    q.push("b");
    REQUIRE(q.toText() == "a b");
    q.clear();
}

TEST_CASE("Queue Free", "[queue]") {
    Queue q;
    q.push("a");
    q.push("b");
    q.clear();
    REQUIRE(q.isEmpty());
    REQUIRE(q.toText() == "");
    REQUIRE(q.print() == "(пусто)");
}

TEST_CASE("Queue Command", "[queue]") {
    Queue q;
    REQUIRE(q.command("QPUSH", {"a"}) == "a");
    REQUIRE(q.command("QPOP", {}) == "a");
    REQUIRE(exitsWithError([&] { q.command("QFOO", {}); }));
}
