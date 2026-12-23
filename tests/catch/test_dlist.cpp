#include <catch2/catch_test_macros.hpp>
#include "../helpers.h"
#include "dlist.h"

TEST_CASE("DList PushHead", "[dlist]") {
    DList l;
    l.pushHead("b");
    REQUIRE(l.toText() == "b");
    l.pushHead("a");
    REQUIRE(l.toText() == "a b");
    REQUIRE(l.getSize() == 2);
    l.clear();
}

TEST_CASE("DList PushTail", "[dlist]") {
    DList l;
    l.pushTail("a");
    REQUIRE(l.getSize() == 1);
    l.pushTail("b");
    REQUIRE(l.toText() == "a b");
    REQUIRE(l.get(l.getSize() - 1) == "b");
    l.clear();
}

TEST_CASE("DList InsertBefore", "[dlist]") {
    DList l;
    l.pushTail("b");
    l.insertBefore("b", "a");
    REQUIRE(l.toText() == "a b");
    l.insertBefore("b", "x");
    REQUIRE(l.toText() == "a x b");
    REQUIRE(exitsWithError([&] { l.insertBefore("z", "y"); }));
    l.clear();
}

TEST_CASE("DList InsertAfter", "[dlist]") {
    DList l;
    l.pushTail("a");
    l.insertAfter("a", "c");
    REQUIRE(l.get(l.getSize() - 1) == "c");
    l.insertAfter("a", "b");
    REQUIRE(l.toText() == "a b c");
    REQUIRE(exitsWithError([&] { l.insertAfter("z", "y"); }));
    l.clear();
}

TEST_CASE("DList DelHead", "[dlist]") {
    DList l;
    l.pushTail("a");
    l.pushTail("b");
    REQUIRE(l.delHead() == "a");
    REQUIRE(l.delHead() == "b");
    REQUIRE(exitsWithError([&] { l.delHead(); }));
    l.clear();
}

TEST_CASE("DList DelTail", "[dlist]") {
    DList l;
    l.pushTail("a");
    l.pushTail("b");
    REQUIRE(l.delTail() == "b");
    REQUIRE(l.get(l.getSize() - 1) == "a");
    l.delTail();
    REQUIRE(exitsWithError([&] { l.delTail(); }));
    l.clear();
}

TEST_CASE("DList DelBefore", "[dlist]") {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.delBefore("c") == "b");
    REQUIRE(l.delBefore("c") == "a");
    REQUIRE(exitsWithError([&] { l.delBefore("c"); }));
    l.clear();
}

TEST_CASE("DList DelAfter", "[dlist]") {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.delAfter("a") == "b");
    REQUIRE(l.delAfter("a") == "c");
    REQUIRE(exitsWithError([&] { l.delAfter("a"); }));
    l.clear();
}

TEST_CASE("DList DelValue", "[dlist]") {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.delValue("b") == "b");
    REQUIRE(l.toText() == "a c");
    REQUIRE(exitsWithError([&] { l.delValue("z"); }));
    l.clear();
}

TEST_CASE("DList Find", "[dlist]") {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.find("a") == 0);
    REQUIRE(l.find("c") == 2);
    REQUIRE(l.find("z") == -1);
    l.clear();
}

TEST_CASE("DList Get", "[dlist]") {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.get(0) == "a");
    REQUIRE(l.get(2) == "c");
    REQUIRE(exitsWithError([&] { l.get(3); }));
    l.clear();
}

TEST_CASE("DList Print", "[dlist]") {
    DList l;
    REQUIRE(l.print() == "(пусто)");
    l.pushTail("a");
    REQUIRE(l.print() == "a");
    l.pushTail("b");
    REQUIRE(l.print() == "a <-> b");
    l.clear();
}

TEST_CASE("DList PrintReverse", "[dlist]") {
    DList l;
    REQUIRE(l.printReverse() == "(пусто)");
    l.pushTail("a");
    REQUIRE(l.printReverse() == "a");
    l.pushTail("b");
    REQUIRE(l.printReverse() == "b <-> a");
    l.clear();
}

TEST_CASE("DList ToText", "[dlist]") {
    DList l;
    REQUIRE(l.toText() == "");
    l.pushTail("a");
    REQUIRE(l.toText() == "a");
    l.pushTail("b");
    REQUIRE(l.toText() == "a b");
    l.clear();
}

TEST_CASE("DList Free", "[dlist]") {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    l.clear();
    REQUIRE(l.toText() == "");
    REQUIRE(l.print() == "(пусто)");
    REQUIRE(l.getSize() == 0);
}

TEST_CASE("DList Command", "[dlist]") {
    DList l;
    l.command("LPUSH", {"b"});
    l.command("LPUSHHEAD", {"a"});
    l.command("LPUSHTAIL", {"d"});
    l.command("LINSERTBEFORE", {"d", "c"});
    l.command("LINSERTAFTER", {"d", "e"});
    REQUIRE(l.command("LPRINTREV", {}) == "e <-> d <-> c <-> b <-> a");
    l.command("LDELBEFORE", {"c"});
    l.command("LDELAFTER", {"c"});
    l.command("LDELHEAD", {});
    l.command("LDELTAIL", {});
    REQUIRE(l.command("LFIND", {"c"}) == "0");
    l.command("LGET", {"0"});
    l.command("LDEL", {"c"});
    REQUIRE(exitsWithError([&] { l.command("LFOO", {}); }));
    l.clear();
}
