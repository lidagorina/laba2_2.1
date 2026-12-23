#include <catch2/catch_test_macros.hpp>
#include "../helpers.h"
#include "tree.h"

TEST_CASE("Tree Insert", "[tree]") {
    Tree t;
    t.insert("A");
    REQUIRE(t.toText() == "A");
    t.insert("B");
    t.insert("C");
    REQUIRE(t.toText() == "A B C");
    REQUIRE(exitsWithError([&] { t.insert("#"); }));
    t.clear();
}

TEST_CASE("Tree InsertAt", "[tree]") {
    Tree t;
    t.insertAt(0, "A");
    t.insertAt(2, "C");
    REQUIRE(t.toText() == "A # C");
    REQUIRE(exitsWithError([&] { t.insertAt(0, "X"); }));
    REQUIRE(exitsWithError([&] { t.insertAt(13, "X"); }));
    t.clear();
}

TEST_CASE("Tree Contains", "[tree]") {
    Tree t;
    REQUIRE_FALSE(t.contains("A"));
    t.insert("A");
    t.insert("B");
    REQUIRE(t.contains("B"));
    REQUIRE_FALSE(t.contains("Z"));
    t.clear();
}

TEST_CASE("Tree IsComplete", "[tree]") {
    Tree t;
    REQUIRE(t.isComplete());
    t.load({"A", "B", "C", "#", "E"});
    REQUIRE_FALSE(t.isComplete());
    t.insert("D");
    REQUIRE(t.isComplete());
    t.clear();
}

TEST_CASE("Tree IsFull", "[tree]") {
    Tree t;
    t.insert("A");
    REQUIRE(t.isFull());
    t.insert("B");
    REQUIRE_FALSE(t.isFull());
    t.insert("C");
    REQUIRE(t.isFull());
    t.clear();
}

TEST_CASE("Tree DrawUpright", "[tree]") {
    Tree t;
    REQUIRE(t.drawUpright() == "(пусто)");
    t.load({"1", "2", "3"});
    REQUIRE(t.drawUpright().find('/') != string::npos);
    REQUIRE(t.drawUpright().find('\\') != string::npos);
    t.clear();
}

TEST_CASE("Tree Print", "[tree]") {
    Tree t;
    REQUIRE(t.print() == "(пусто)");
    t.load({"1", "2", "3"});
    REQUIRE(t.print().find("1 [0]") == 0u);
    REQUIRE(t.print().find("По уровням: 1 2 3") != string::npos);
    t.clear();
}

TEST_CASE("Tree ToText", "[tree]") {
    Tree t;
    REQUIRE(t.toText() == "");
    t.insert("A");
    REQUIRE(t.toText() == "A");
    t.insertAt(2, "C");
    REQUIRE(t.toText() == "A # C");
    t.clear();
}

TEST_CASE("Tree Load", "[tree]") {
    Tree t;
    t.load({"A", "B", "C", "#", "E"});
    REQUIRE(t.toText() == "A B C # E");
    REQUIRE(t.contains("E"));
    REQUIRE(exitsWithError([&] { t.load({"X"}); }));
    t.clear();
}

TEST_CASE("Tree Free", "[tree]") {
    Tree t;
    t.clear();
    REQUIRE(t.isEmpty());
    t.load({"A", "B", "C"});
    t.clear();
    REQUIRE(t.isEmpty());
    REQUIRE(t.toText() == "");
}

TEST_CASE("Tree Command", "[tree]") {
    Tree t;
    t.command("TINSERT", {"10"});
    t.command("TINSERTAT", {"1", "20"});
    REQUIRE(t.command("TGET", {"20"}) == "TRUE");
    t.command("TISCOMPLETE", {});
    t.command("TISFULL", {});
    t.command("TDRAW", {});
    REQUIRE(t.command("TGET", {"99"}) == "FALSE");
    REQUIRE(exitsWithError([&] { t.command("TFOO", {}); }));
    t.clear();
}
