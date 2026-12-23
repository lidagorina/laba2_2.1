#include <boost/test/unit_test.hpp>
#include "../helpers.h"
#include "tree.h"

BOOST_AUTO_TEST_SUITE(TreeSuite)

BOOST_AUTO_TEST_CASE(Insert) {
    Tree t;
    t.insert("A");
    BOOST_TEST(t.toText() == "A");
    t.insert("B");
    t.insert("C");
    BOOST_TEST(t.toText() == "A B C");
    BOOST_TEST(exitsWithError([&] { t.insert("#"); }));
    t.clear();
}

BOOST_AUTO_TEST_CASE(InsertAt) {
    Tree t;
    t.insertAt(0, "A");
    t.insertAt(2, "C");
    BOOST_TEST(t.toText() == "A # C");
    BOOST_TEST(exitsWithError([&] { t.insertAt(0, "X"); }));
    BOOST_TEST(exitsWithError([&] { t.insertAt(13, "X"); }));
    t.clear();
}

BOOST_AUTO_TEST_CASE(Contains) {
    Tree t;
    BOOST_TEST(!t.contains("A"));
    t.insert("A");
    t.insert("B");
    BOOST_TEST(t.contains("B"));
    BOOST_TEST(!t.contains("Z"));
    t.clear();
}

BOOST_AUTO_TEST_CASE(IsComplete) {
    Tree t;
    BOOST_TEST(t.isComplete());
    t.load({"A", "B", "C", "#", "E"});
    BOOST_TEST(!t.isComplete());
    t.insert("D");
    BOOST_TEST(t.isComplete());
    t.clear();
}

BOOST_AUTO_TEST_CASE(IsFull) {
    Tree t;
    t.insert("A");
    BOOST_TEST(t.isFull());
    t.insert("B");
    BOOST_TEST(!t.isFull());
    t.insert("C");
    BOOST_TEST(t.isFull());
    t.clear();
}

BOOST_AUTO_TEST_CASE(DrawUpright) {
    Tree t;
    BOOST_TEST(t.drawUpright() == "(пусто)");
    t.load({"1", "2", "3"});
    BOOST_TEST(t.drawUpright().find('/') != string::npos);
    BOOST_TEST(t.drawUpright().find('\\') != string::npos);
    t.clear();
}

BOOST_AUTO_TEST_CASE(Print) {
    Tree t;
    BOOST_TEST(t.print() == "(пусто)");
    t.load({"1", "2", "3"});
    BOOST_TEST(t.print().find("1 [0]") == 0u);
    BOOST_TEST(t.print().find("По уровням: 1 2 3") != string::npos);
    t.clear();
}

BOOST_AUTO_TEST_CASE(ToText) {
    Tree t;
    BOOST_TEST(t.toText() == "");
    t.insert("A");
    BOOST_TEST(t.toText() == "A");
    t.insertAt(2, "C");
    BOOST_TEST(t.toText() == "A # C");
    t.clear();
}

BOOST_AUTO_TEST_CASE(Load) {
    Tree t;
    t.load({"A", "B", "C", "#", "E"});
    BOOST_TEST(t.toText() == "A B C # E");
    BOOST_TEST(t.contains("E"));
    BOOST_TEST(exitsWithError([&] { t.load({"X"}); }));
    t.clear();
}

BOOST_AUTO_TEST_CASE(Free) {
    Tree t;
    t.clear();
    BOOST_TEST(t.isEmpty());
    t.load({"A", "B", "C"});
    t.clear();
    BOOST_TEST(t.isEmpty());
    BOOST_TEST(t.toText() == "");
}

BOOST_AUTO_TEST_CASE(Command) {
    Tree t;
    t.command("TINSERT", {"10"});
    t.command("TINSERTAT", {"1", "20"});
    BOOST_TEST(t.command("TGET", {"20"}) == "TRUE");
    t.command("TISCOMPLETE", {});
    t.command("TISFULL", {});
    t.command("TDRAW", {});
    BOOST_TEST(t.command("TGET", {"99"}) == "FALSE");
    BOOST_TEST(exitsWithError([&] { t.command("TFOO", {}); }));
    t.clear();
}

BOOST_AUTO_TEST_SUITE_END()
