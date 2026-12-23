#include <boost/test/unit_test.hpp>
#include "../helpers.h"
#include "flist.h"

BOOST_AUTO_TEST_SUITE(FListSuite)

BOOST_AUTO_TEST_CASE(PushHead) {
    FList l;
    l.pushHead("b");
    BOOST_TEST(l.toText() == "b");
    l.pushHead("a");
    BOOST_TEST(l.toText() == "a b");
    BOOST_TEST(l.getSize() == 2);
    l.clear();
}

BOOST_AUTO_TEST_CASE(PushTail) {
    FList l;
    l.pushTail("a");
    BOOST_TEST(l.getSize() == 1);
    l.pushTail("b");
    BOOST_TEST(l.toText() == "a b");
    BOOST_TEST(l.get(l.getSize() - 1) == "b");
    l.clear();
}

BOOST_AUTO_TEST_CASE(InsertBefore) {
    FList l;
    l.pushTail("b");
    l.insertBefore("b", "a");
    BOOST_TEST(l.toText() == "a b");
    l.insertBefore("b", "x");
    BOOST_TEST(l.toText() == "a x b");
    BOOST_TEST(exitsWithError([&] { l.insertBefore("z", "y"); }));
    l.clear();
}

BOOST_AUTO_TEST_CASE(InsertAfter) {
    FList l;
    l.pushTail("a");
    l.insertAfter("a", "c");
    BOOST_TEST(l.get(l.getSize() - 1) == "c");
    l.insertAfter("a", "b");
    BOOST_TEST(l.toText() == "a b c");
    BOOST_TEST(exitsWithError([&] { l.insertAfter("z", "y"); }));
    l.clear();
}

BOOST_AUTO_TEST_CASE(DelHead) {
    FList l;
    l.pushTail("a");
    l.pushTail("b");
    BOOST_TEST(l.delHead() == "a");
    BOOST_TEST(l.delHead() == "b");
    BOOST_TEST(exitsWithError([&] { l.delHead(); }));
    l.clear();
}

BOOST_AUTO_TEST_CASE(DelTail) {
    FList l;
    l.pushTail("a");
    l.pushTail("b");
    BOOST_TEST(l.delTail() == "b");
    BOOST_TEST(l.get(l.getSize() - 1) == "a");
    l.delTail();
    BOOST_TEST(exitsWithError([&] { l.delTail(); }));
    l.clear();
}

BOOST_AUTO_TEST_CASE(DelBefore) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    BOOST_TEST(l.delBefore("c") == "b");
    BOOST_TEST(l.delBefore("c") == "a");
    BOOST_TEST(exitsWithError([&] { l.delBefore("c"); }));
    l.clear();
}

BOOST_AUTO_TEST_CASE(DelAfter) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    BOOST_TEST(l.delAfter("a") == "b");
    BOOST_TEST(l.delAfter("a") == "c");
    BOOST_TEST(exitsWithError([&] { l.delAfter("a"); }));
    l.clear();
}

BOOST_AUTO_TEST_CASE(DelValue) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    BOOST_TEST(l.delValue("b") == "b");
    BOOST_TEST(l.toText() == "a c");
    BOOST_TEST(exitsWithError([&] { l.delValue("z"); }));
    l.clear();
}

BOOST_AUTO_TEST_CASE(Find) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    BOOST_TEST(l.find("a") == 0);
    BOOST_TEST(l.find("c") == 2);
    BOOST_TEST(l.find("z") == -1);
    l.clear();
}

BOOST_AUTO_TEST_CASE(Get) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    BOOST_TEST(l.get(0) == "a");
    BOOST_TEST(l.get(2) == "c");
    BOOST_TEST(exitsWithError([&] { l.get(3); }));
    l.clear();
}

BOOST_AUTO_TEST_CASE(Print) {
    FList l;
    BOOST_TEST(l.print() == "(пусто)");
    l.pushTail("a");
    BOOST_TEST(l.print() == "a");
    l.pushTail("b");
    BOOST_TEST(l.print() == "a -> b");
    l.clear();
}

BOOST_AUTO_TEST_CASE(PrintReverse) {
    FList l;
    BOOST_TEST(l.printReverse() == "(пусто)");
    l.pushTail("a");
    BOOST_TEST(l.printReverse() == "a");
    l.pushTail("b");
    BOOST_TEST(l.printReverse() == "b -> a");
    l.clear();
}

BOOST_AUTO_TEST_CASE(ToText) {
    FList l;
    BOOST_TEST(l.toText() == "");
    l.pushTail("a");
    BOOST_TEST(l.toText() == "a");
    l.pushTail("b");
    BOOST_TEST(l.toText() == "a b");
    l.clear();
}

BOOST_AUTO_TEST_CASE(Free) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    l.clear();
    BOOST_TEST(l.toText() == "");
    BOOST_TEST(l.print() == "(пусто)");
    BOOST_TEST(l.getSize() == 0);
}

BOOST_AUTO_TEST_CASE(Command) {
    FList l;
    l.command("FPUSH", {"b"});
    l.command("FPUSHHEAD", {"a"});
    l.command("FPUSHTAIL", {"d"});
    l.command("FINSERTBEFORE", {"d", "c"});
    l.command("FINSERTAFTER", {"d", "e"});
    BOOST_TEST(l.command("FPRINTREV", {}) == "e -> d -> c -> b -> a");
    l.command("FDELBEFORE", {"c"});
    l.command("FDELAFTER", {"c"});
    l.command("FDELHEAD", {});
    l.command("FDELTAIL", {});
    BOOST_TEST(l.command("FFIND", {"c"}) == "0");
    l.command("FGET", {"0"});
    l.command("FDEL", {"c"});
    BOOST_TEST(exitsWithError([&] { l.command("FFOO", {}); }));
    l.clear();
}

BOOST_AUTO_TEST_SUITE_END()
