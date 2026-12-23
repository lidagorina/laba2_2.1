#include <boost/test/unit_test.hpp>
#include "../helpers.h"
#include "stack.h"

BOOST_AUTO_TEST_SUITE(StackSuite)

BOOST_AUTO_TEST_CASE(Push) {
    Stack s;
    s.push("a");
    BOOST_TEST(s.toText() == "a");
    s.push("b");
    BOOST_TEST(!s.isEmpty());
    BOOST_TEST(s.toText() == "b a");
    s.clear();
}

BOOST_AUTO_TEST_CASE(Pop) {
    Stack s;
    s.push("a");
    s.push("b");
    BOOST_TEST(s.pop() == "b");
    BOOST_TEST(s.pop() == "a");
    BOOST_TEST(exitsWithError([&] { s.pop(); }));
}

BOOST_AUTO_TEST_CASE(Print) {
    Stack s;
    BOOST_TEST(s.print() == "(пусто)");
    s.push("a");
    BOOST_TEST(s.print() == "вершина - a");
    s.push("b");
    BOOST_TEST(s.print() == "вершина - b | a");
    s.clear();
}

BOOST_AUTO_TEST_CASE(ToText) {
    Stack s;
    BOOST_TEST(s.toText() == "");
    s.push("a");
    BOOST_TEST(s.toText() == "a");
    s.push("b");
    BOOST_TEST(s.toText() == "b a");
    s.clear();
}

BOOST_AUTO_TEST_CASE(Free) {
    Stack s;
    s.clear();
    BOOST_TEST(s.isEmpty());
    s.push("a");
    s.push("b");
    s.clear();
    BOOST_TEST(s.isEmpty());
    BOOST_TEST(s.print() == "(пусто)");
}

BOOST_AUTO_TEST_CASE(Command) {
    Stack s;
    BOOST_TEST(s.command("SPUSH", {"a"}) == "a");
    BOOST_TEST(s.command("SPOP", {}) == "a");
    BOOST_TEST(exitsWithError([&] { s.command("SFOO", {}); }));
}

BOOST_AUTO_TEST_SUITE_END()
