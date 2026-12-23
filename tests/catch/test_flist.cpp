#include <catch2/catch_test_macros.hpp>
#include "../helpers.h"
#include "flist.h"

TEST_CASE("FList PushHead", "[flist]") {
    FList l;
    l.pushHead("b");
    REQUIRE(l.toText() == "b");
    l.pushHead("a");
    REQUIRE(l.toText() == "a b");
    REQUIRE(l.getSize() == 2);
    l.clear();
}

TEST_CASE("FList PushTail", "[flist]") {
    FList l;
    l.pushTail("a");
    REQUIRE(l.getSize() == 1);
    l.pushTail("b");
    REQUIRE(l.toText() == "a b");
    REQUIRE(l.get(l.getSize() - 1) == "b");
    l.clear();
}

TEST_CASE("FList InsertBefore", "[flist]") {
    FList l;
    l.pushTail("b");
    l.insertBefore("b", "a");
    REQUIRE(l.toText() == "a b");
    l.insertBefore("b", "x");
    REQUIRE(l.toText() == "a x b");
    REQUIRE(exitsWithError([&] { l.insertBefore("z", "y"); }));
    l.clear();
}

TEST_CASE("FList InsertAfter", "[flist]") {
    FList l;
    l.pushTail("a");
    l.insertAfter("a", "c");
    REQUIRE(l.get(l.getSize() - 1) == "c");
    l.insertAfter("a", "b");
    REQUIRE(l.toText() == "a b c");
    REQUIRE(exitsWithError([&] { l.insertAfter("z", "y"); }));
    l.clear();
}

TEST_CASE("FList DelHead", "[flist]") {
    FList l;
    l.pushTail("a");
    l.pushTail("b");
    REQUIRE(l.delHead() == "a");
    REQUIRE(l.delHead() == "b");
    REQUIRE(exitsWithError([&] { l.delHead(); }));
    l.clear();
}

TEST_CASE("FList DelTail", "[flist]") {
    FList l;
    l.pushTail("a");
    l.pushTail("b");
    REQUIRE(l.delTail() == "b");
    REQUIRE(l.get(l.getSize() - 1) == "a");
    l.delTail();
    REQUIRE(exitsWithError([&] { l.delTail(); }));
    l.clear();
}

TEST_CASE("FList DelBefore", "[flist]") {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.delBefore("c") == "b");
    REQUIRE(l.delBefore("c") == "a");
    REQUIRE(exitsWithError([&] { l.delBefore("c"); }));
    l.clear();
}

TEST_CASE("FList DelAfter", "[flist]") {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.delAfter("a") == "b");
    REQUIRE(l.delAfter("a") == "c");
    REQUIRE(exitsWithError([&] { l.delAfter("a"); }));
    l.clear();
}

TEST_CASE("FList DelValue", "[flist]") {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.delValue("b") == "b");
    REQUIRE(l.toText() == "a c");
    REQUIRE(exitsWithError([&] { l.delValue("z"); }));
    l.clear();
}

TEST_CASE("FList Find", "[flist]") {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.find("a") == 0);
    REQUIRE(l.find("c") == 2);
    REQUIRE(l.find("z") == -1);
    l.clear();
}

TEST_CASE("FList Get", "[flist]") {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    REQUIRE(l.get(0) == "a");
    REQUIRE(l.get(2) == "c");
    REQUIRE(exitsWithError([&] { l.get(3); }));
    l.clear();
}

TEST_CASE("FList Print", "[flist]") {
    FList l;
    REQUIRE(l.print() == "(пусто)");
    l.pushTail("a");
    REQUIRE(l.print() == "a");
    l.pushTail("b");
    REQUIRE(l.print() == "a -> b");
    l.clear();
}

TEST_CASE("FList PrintReverse", "[flist]") {
    FList l;
    REQUIRE(l.printReverse() == "(пусто)");
    l.pushTail("a");
    REQUIRE(l.printReverse() == "a");
    l.pushTail("b");
    REQUIRE(l.printReverse() == "b -> a");
    l.clear();
}

TEST_CASE("FList ToText", "[flist]") {
    FList l;
    REQUIRE(l.toText() == "");
    l.pushTail("a");
    REQUIRE(l.toText() == "a");
    l.pushTail("b");
    REQUIRE(l.toText() == "a b");
    l.clear();
}

TEST_CASE("FList Free", "[flist]") {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    l.clear();
    REQUIRE(l.toText() == "");
    REQUIRE(l.print() == "(пусто)");
    REQUIRE(l.getSize() == 0);
}

TEST_CASE("FList Command", "[flist]") {
    FList l;
    l.command("FPUSH", {"b"});
    l.command("FPUSHHEAD", {"a"});
    l.command("FPUSHTAIL", {"d"});
    l.command("FINSERTBEFORE", {"d", "c"});
    l.command("FINSERTAFTER", {"d", "e"});
    REQUIRE(l.command("FPRINTREV", {}) == "e -> d -> c -> b -> a");
    l.command("FDELBEFORE", {"c"});
    l.command("FDELAFTER", {"c"});
    l.command("FDELHEAD", {});
    l.command("FDELTAIL", {});
    REQUIRE(l.command("FFIND", {"c"}) == "0");
    l.command("FGET", {"0"});
    l.command("FDEL", {"c"});
    REQUIRE(exitsWithError([&] { l.command("FFOO", {}); }));
    l.clear();
}
