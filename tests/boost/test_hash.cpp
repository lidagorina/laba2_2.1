#include <boost/test/unit_test.hpp>
#include "../helpers.h"
#include "hash.h"

BOOST_AUTO_TEST_SUITE(HashSuite)

BOOST_AUTO_TEST_CASE(Set) {
    Hash h;
    h.set("a", "1");
    BOOST_TEST(h.get("a") == "1");
    h.set("a", "2");
    BOOST_TEST(h.get("a") == "2");
    BOOST_TEST(exitsWithError([&] { h.set("", "x"); }));
    h.clear();
}

BOOST_AUTO_TEST_CASE(Rehash) {
    Hash h;
    for (int i = 0; i < 100; i++) h.set("k" + to_string(i), to_string(i));
    BOOST_TEST(h.getSize() == 100);
    BOOST_TEST(h.getCapacity() >= 100);
    BOOST_TEST(h.get("k77") == "77");
    h.clear();
}

BOOST_AUTO_TEST_CASE(Get) {
    Hash h;
    h.set("name", "Alice");
    h.set("city", "Nsk");
    BOOST_TEST(h.get("name") == "Alice");
    BOOST_TEST(h.get("city") == "Nsk");
    BOOST_TEST(exitsWithError([&] { h.get("age"); }));
    h.clear();
}

BOOST_AUTO_TEST_CASE(Contains) {
    Hash h;
    BOOST_TEST(!h.contains("a"));
    h.set("a", "1");
    BOOST_TEST(h.contains("a"));
    BOOST_TEST(!h.contains("b"));
    h.clear();
}

BOOST_AUTO_TEST_CASE(Delete) {
    Hash h;
    BOOST_TEST(exitsWithError([&] { h.remove("a"); }));
    h.set("a", "1");
    BOOST_TEST(h.remove("a") == "1");
    BOOST_TEST(!h.contains("a"));
    h.clear();
}

BOOST_AUTO_TEST_CASE(DeleteChain) {
    Hash h;
    for (int i = 0; i < 20; i++) h.set("k" + to_string(i), to_string(i));
    BOOST_TEST(exitsWithError([&] { h.remove("nokey"); }));
    for (int i = 19; i >= 0; i--) h.remove("k" + to_string(i));
    BOOST_TEST(h.getSize() == 0);
    BOOST_TEST(!h.contains("k5"));
    h.clear();
}

BOOST_AUTO_TEST_CASE(Size) {
    Hash h;
    BOOST_TEST(h.getSize() == 0);
    h.set("a", "1");
    h.set("a", "2");
    BOOST_TEST(h.getSize() == 1);
    h.set("b", "3");
    BOOST_TEST(h.getSize() == 2);
    h.clear();
}

BOOST_AUTO_TEST_CASE(Print) {
    Hash h;
    BOOST_TEST(h.print() == "{}");
    h.set("a", "1");
    BOOST_TEST(h.print() == "{a: 1}");
    h.set("b", "2");
    BOOST_TEST(h.print().size() == 12u);
    h.clear();
}

BOOST_AUTO_TEST_CASE(ToText) {
    Hash h;
    BOOST_TEST(h.toText() == "");
    h.set("a", "1");
    BOOST_TEST(h.toText() == "a 1");
    h.set("b", "2");
    BOOST_TEST(h.toText().size() == 7u);
    h.clear();
}

BOOST_AUTO_TEST_CASE(Free) {
    Hash h;
    h.set("a", "1");
    h.clear();
    BOOST_TEST(h.getCapacity() == 0);
    BOOST_TEST(h.getSize() == 0);
    BOOST_TEST(!h.contains("a"));
}

BOOST_AUTO_TEST_CASE(Command) {
    Hash h;
    BOOST_TEST(h.command("HCREATE", {}) == "OK - создали");
    h.command("HSET", {"x", "10"});
    BOOST_TEST(h.command("HGET", {"x"}) == "10");
    BOOST_TEST(h.command("HCONTAINS", {"x"}) == "TRUE");
    BOOST_TEST(h.command("HCONTAINS", {"y"}) == "FALSE");
    BOOST_TEST(h.command("HSIZE", {}) == "1");
    BOOST_TEST(h.command("HPRINT", {}) == "{x: 10}");
    BOOST_TEST(h.command("HTOTEXT", {}) == "x 10");
    BOOST_TEST(h.command("HDEL", {"x"}) == "10");
    BOOST_TEST(exitsWithError([&] { h.command("HFOO", {}); }));
    h.clear();
}

BOOST_AUTO_TEST_SUITE_END()
