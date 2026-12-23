#include <boost/test/unit_test.hpp>
#include "../helpers.h"
#include "queue.h"

BOOST_AUTO_TEST_SUITE(QueueSuite)

BOOST_AUTO_TEST_CASE(Push) {
    Queue q;
    q.push("a");
    BOOST_TEST(q.toText() == "a");
    q.push("b");
    BOOST_TEST(q.print() == "начало - a | b - конец");
    BOOST_TEST(q.toText() == "a b");
    q.clear();
}

BOOST_AUTO_TEST_CASE(Pop) {
    Queue q;
    q.push("a");
    q.push("b");
    BOOST_TEST(q.pop() == "a");
    BOOST_TEST(q.pop() == "b");
    BOOST_TEST(exitsWithError([&] { q.pop(); }));
}

BOOST_AUTO_TEST_CASE(Print) {
    Queue q;
    BOOST_TEST(q.print() == "(пусто)");
    q.push("a");
    BOOST_TEST(q.print() == "начало - a - конец");
    q.push("b");
    BOOST_TEST(q.print() == "начало - a | b - конец");
    q.clear();
}

BOOST_AUTO_TEST_CASE(ToText) {
    Queue q;
    BOOST_TEST(q.toText() == "");
    q.push("a");
    BOOST_TEST(q.toText() == "a");
    q.push("b");
    BOOST_TEST(q.toText() == "a b");
    q.clear();
}

BOOST_AUTO_TEST_CASE(Free) {
    Queue q;
    q.push("a");
    q.push("b");
    q.clear();
    BOOST_TEST(q.isEmpty());
    BOOST_TEST(q.toText() == "");
    BOOST_TEST(q.print() == "(пусто)");
}

BOOST_AUTO_TEST_CASE(Command) {
    Queue q;
    BOOST_TEST(q.command("QPUSH", {"a"}) == "a");
    BOOST_TEST(q.command("QPOP", {}) == "a");
    BOOST_TEST(exitsWithError([&] { q.command("QFOO", {}); }));
}

BOOST_AUTO_TEST_SUITE_END()
