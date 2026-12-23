#include <gtest/gtest.h>
#include "dlist.h"

TEST(DListTest, PushHead) {
    DList l;
    l.pushHead("b");
    EXPECT_EQ(l.toText(), "b");
    l.pushHead("a");
    EXPECT_EQ(l.toText(), "a b");
    EXPECT_EQ(l.getSize(), 2);
    l.clear();
}

TEST(DListTest, PushTail) {
    DList l;
    l.pushTail("a");
    EXPECT_EQ(l.getSize(), 1);
    l.pushTail("b");
    EXPECT_EQ(l.toText(), "a b");
    EXPECT_EQ(l.get(l.getSize() - 1), "b");
    l.clear();
}

TEST(DListTest, InsertBefore) {
    DList l;
    l.pushTail("b");
    l.insertBefore("b", "a");
    EXPECT_EQ(l.toText(), "a b");
    l.insertBefore("b", "x");
    EXPECT_EQ(l.toText(), "a x b");
    EXPECT_EXIT(l.insertBefore("z", "y"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(DListTest, InsertAfter) {
    DList l;
    l.pushTail("a");
    l.insertAfter("a", "c");
    EXPECT_EQ(l.get(l.getSize() - 1), "c");
    l.insertAfter("a", "b");
    EXPECT_EQ(l.toText(), "a b c");
    EXPECT_EXIT(l.insertAfter("z", "y"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(DListTest, DelHead) {
    DList l;
    l.pushTail("a");
    l.pushTail("b");
    EXPECT_EQ(l.delHead(), "a");
    EXPECT_EQ(l.delHead(), "b");
    EXPECT_EXIT(l.delHead(), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(DListTest, DelTail) {
    DList l;
    l.pushTail("a");
    l.pushTail("b");
    EXPECT_EQ(l.delTail(), "b");
    EXPECT_EQ(l.get(l.getSize() - 1), "a");
    l.delTail();
    EXPECT_EXIT(l.delTail(), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(DListTest, DelBefore) {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.delBefore("c"), "b");
    EXPECT_EQ(l.delBefore("c"), "a");
    EXPECT_EXIT(l.delBefore("c"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(DListTest, DelAfter) {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.delAfter("a"), "b");
    EXPECT_EQ(l.delAfter("a"), "c");
    EXPECT_EXIT(l.delAfter("a"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(DListTest, DelValue) {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.delValue("b"), "b");
    EXPECT_EQ(l.toText(), "a c");
    EXPECT_EXIT(l.delValue("z"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(DListTest, Find) {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.find("a"), 0);
    EXPECT_EQ(l.find("c"), 2);
    EXPECT_EQ(l.find("z"), -1);
    l.clear();
}

TEST(DListTest, Get) {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.get(0), "a");
    EXPECT_EQ(l.get(2), "c");
    EXPECT_EXIT(l.get(3), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(DListTest, Print) {
    DList l;
    EXPECT_EQ(l.print(), "(пусто)");
    l.pushTail("a");
    EXPECT_EQ(l.print(), "a");
    l.pushTail("b");
    EXPECT_EQ(l.print(), "a <-> b");
    l.clear();
}

TEST(DListTest, PrintReverse) {
    DList l;
    EXPECT_EQ(l.printReverse(), "(пусто)");
    l.pushTail("a");
    EXPECT_EQ(l.printReverse(), "a");
    l.pushTail("b");
    EXPECT_EQ(l.printReverse(), "b <-> a");
    l.clear();
}

TEST(DListTest, ToText) {
    DList l;
    EXPECT_EQ(l.toText(), "");
    l.pushTail("a");
    EXPECT_EQ(l.toText(), "a");
    l.pushTail("b");
    EXPECT_EQ(l.toText(), "a b");
    l.clear();
}

TEST(DListTest, Free) {
    DList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    l.clear();
    EXPECT_EQ(l.toText(), "");
    EXPECT_EQ(l.print(), "(пусто)");
    EXPECT_EQ(l.getSize(), 0);
}

TEST(DListTest, Command) {
    DList l;
    l.command("LPUSH", {"b"});
    l.command("LPUSHHEAD", {"a"});
    l.command("LPUSHTAIL", {"d"});
    l.command("LINSERTBEFORE", {"d", "c"});
    l.command("LINSERTAFTER", {"d", "e"});
    EXPECT_EQ(l.command("LPRINTREV", {}), "e <-> d <-> c <-> b <-> a");
    l.command("LDELBEFORE", {"c"});
    l.command("LDELAFTER", {"c"});
    l.command("LDELHEAD", {});
    l.command("LDELTAIL", {});
    EXPECT_EQ(l.command("LFIND", {"c"}), "0");
    l.command("LGET", {"0"});
    l.command("LDEL", {"c"});
    EXPECT_EXIT(l.command("LFOO", {}), ::testing::ExitedWithCode(1), "");
    l.clear();
}
