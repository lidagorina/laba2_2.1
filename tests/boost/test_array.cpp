#include <boost/test/unit_test.hpp>
#include "../helpers.h"
#include "array.h"

BOOST_AUTO_TEST_SUITE(ArraySuite)

BOOST_AUTO_TEST_CASE(Push) {
    Array a;
    a.push("a");
    BOOST_TEST(a.getSize() == 1);
    for (int i = 0; i < 9; i++) a.push("x");
    BOOST_TEST(a.getSize() == 10);
    BOOST_TEST(a.getCapacity() == 16);
    a.clear();
}

BOOST_AUTO_TEST_CASE(Insert) {
    Array a;
    a.insert(0, "b");
    a.insert(0, "a");
    BOOST_TEST(a.toText() == "a b");
    a.insert(2, "c");
    BOOST_TEST(a.toText() == "a b c");
    BOOST_TEST(exitsWithError([&] { a.insert(5, "x"); }));
    a.clear();
}

BOOST_AUTO_TEST_CASE(Get) {
    Array a;
    a.push("a");
    a.push("b");
    BOOST_TEST(a.get(0) == "a");
    BOOST_TEST(a.get(1) == "b");
    BOOST_TEST(exitsWithError([&] { a.get(2); }));
    a.clear();
}

BOOST_AUTO_TEST_CASE(Set) {
    Array a;
    a.push("a");
    a.set(0, "z");
    BOOST_TEST(a.get(0) == "z");
    BOOST_TEST(a.getSize() == 1);
    BOOST_TEST(exitsWithError([&] { a.set(1, "x"); }));
    a.clear();
}

BOOST_AUTO_TEST_CASE(Delete) {
    Array a;
    for (string v : {"a", "b", "c"}) a.push(v);
    BOOST_TEST(a.remove(1) == "b");
    BOOST_TEST(a.toText() == "a c");
    BOOST_TEST(exitsWithError([&] { a.remove(2); }));
    a.clear();
}

BOOST_AUTO_TEST_CASE(Print) {
    Array a;
    BOOST_TEST(a.print() == "[] - красивый вывод");
    a.push("a");
    BOOST_TEST(a.print() == "[a] - красивый вывод");
    a.push("b");
    BOOST_TEST(a.print() == "[a, b] - красивый вывод");
    a.clear();
}

BOOST_AUTO_TEST_CASE(ToText) {
    Array a;
    BOOST_TEST(a.toText() == "");
    a.push("a");
    BOOST_TEST(a.toText() == "a");
    a.push("b");
    BOOST_TEST(a.toText() == "a b");
    a.clear();
}

BOOST_AUTO_TEST_CASE(Free) {
    Array a;
    a.push("a");
    a.clear();
    BOOST_TEST(a.getSize() == 0);
    BOOST_TEST(a.getCapacity() == 0);
    a.push("b");
    BOOST_TEST(a.get(0) == "b");
    a.clear();
}

BOOST_AUTO_TEST_CASE(Command) {
    Array a;
    BOOST_TEST(a.command("MCREATE", {}) == "OK - создали");
    a.command("MPUSH", {"x"});
    a.command("MINSERT", {"0", "y"});
    a.command("MSET", {"1", "z"});
    BOOST_TEST(a.command("MGET", {"1"}) == "z");
    a.command("MDEL", {"0"});
    BOOST_TEST(a.command("MLEN", {}) == "1");
    BOOST_TEST(exitsWithError([&] { a.command("MFOO", {}); }));
    a.clear();
}

BOOST_AUTO_TEST_SUITE_END()
