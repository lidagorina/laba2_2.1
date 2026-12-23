#include <catch2/catch_test_macros.hpp>
#include "../helpers.h"
#include "hash.h"

TEST_CASE("Hash Set", "[hash]") {
    Hash h;
    h.set("a", "1");
    REQUIRE(h.get("a") == "1");
    h.set("a", "2");
    REQUIRE(h.get("a") == "2");
    REQUIRE(exitsWithError([&] { h.set("", "x"); }));
    h.clear();
}

TEST_CASE("Hash Rehash", "[hash]") {
    Hash h;
    for (int i = 0; i < 100; i++) h.set("k" + to_string(i), to_string(i));
    REQUIRE(h.getSize() == 100);
    REQUIRE(h.getCapacity() >= 100);
    REQUIRE(h.get("k77") == "77");
    h.clear();
}

TEST_CASE("Hash Get", "[hash]") {
    Hash h;
    h.set("name", "Alice");
    h.set("city", "Nsk");
    REQUIRE(h.get("name") == "Alice");
    REQUIRE(h.get("city") == "Nsk");
    REQUIRE(exitsWithError([&] { h.get("age"); }));
    h.clear();
}

TEST_CASE("Hash Contains", "[hash]") {
    Hash h;
    REQUIRE_FALSE(h.contains("a"));
    h.set("a", "1");
    REQUIRE(h.contains("a"));
    REQUIRE_FALSE(h.contains("b"));
    h.clear();
}

TEST_CASE("Hash Delete", "[hash]") {
    Hash h;
    REQUIRE(exitsWithError([&] { h.remove("a"); }));
    h.set("a", "1");
    REQUIRE(h.remove("a") == "1");
    REQUIRE_FALSE(h.contains("a"));
    h.clear();
}

TEST_CASE("Hash DeleteChain", "[hash]") {
    Hash h;
    for (int i = 0; i < 20; i++) h.set("k" + to_string(i), to_string(i));
    REQUIRE(exitsWithError([&] { h.remove("nokey"); }));
    for (int i = 19; i >= 0; i--) h.remove("k" + to_string(i));
    REQUIRE(h.getSize() == 0);
    REQUIRE_FALSE(h.contains("k5"));
    h.clear();
}

TEST_CASE("Hash Size", "[hash]") {
    Hash h;
    REQUIRE(h.getSize() == 0);
    h.set("a", "1");
    h.set("a", "2");
    REQUIRE(h.getSize() == 1);
    h.set("b", "3");
    REQUIRE(h.getSize() == 2);
    h.clear();
}

TEST_CASE("Hash Print", "[hash]") {
    Hash h;
    REQUIRE(h.print() == "{}");
    h.set("a", "1");
    REQUIRE(h.print() == "{a: 1}");
    h.set("b", "2");
    REQUIRE(h.print().size() == 12u);
    h.clear();
}

TEST_CASE("Hash ToText", "[hash]") {
    Hash h;
    REQUIRE(h.toText() == "");
    h.set("a", "1");
    REQUIRE(h.toText() == "a 1");
    h.set("b", "2");
    REQUIRE(h.toText().size() == 7u);
    h.clear();
}

TEST_CASE("Hash Free", "[hash]") {
    Hash h;
    h.set("a", "1");
    h.clear();
    REQUIRE(h.getCapacity() == 0);
    REQUIRE(h.getSize() == 0);
    REQUIRE_FALSE(h.contains("a"));
}

TEST_CASE("Hash Command", "[hash]") {
    Hash h;
    REQUIRE(h.command("HCREATE", {}) == "OK - создали");
    h.command("HSET", {"x", "10"});
    REQUIRE(h.command("HGET", {"x"}) == "10");
    REQUIRE(h.command("HCONTAINS", {"x"}) == "TRUE");
    REQUIRE(h.command("HCONTAINS", {"y"}) == "FALSE");
    REQUIRE(h.command("HSIZE", {}) == "1");
    REQUIRE(h.command("HPRINT", {}) == "{x: 10}");
    REQUIRE(h.command("HTOTEXT", {}) == "x 10");
    REQUIRE(h.command("HDEL", {"x"}) == "10");
    REQUIRE(exitsWithError([&] { h.command("HFOO", {}); }));
    h.clear();
}
