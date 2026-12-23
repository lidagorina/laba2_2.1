#include <gtest/gtest.h>
#include "flist.h"

TEST(FListTest, PushHead) {
    FList l;
    l.pushHead("b");
    EXPECT_EQ(l.toText(), "b");
    l.pushHead("a");
    EXPECT_EQ(l.toText(), "a b");
    EXPECT_EQ(l.getSize(), 2);
    l.clear();
}

TEST(FListTest, PushTail) {
    FList l;
    l.pushTail("a");
    EXPECT_EQ(l.getSize(), 1);
    l.pushTail("b");
    EXPECT_EQ(l.toText(), "a b");
    EXPECT_EQ(l.get(l.getSize() - 1), "b");
    l.clear();
}

TEST(FListTest, InsertBefore) {
    FList l;
    l.pushTail("b");
    l.insertBefore("b", "a");
    EXPECT_EQ(l.toText(), "a b");
    l.insertBefore("b", "x");
    EXPECT_EQ(l.toText(), "a x b");
    EXPECT_EXIT(l.insertBefore("z", "y"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(FListTest, InsertAfter) {
    FList l;
    l.pushTail("a");
    l.insertAfter("a", "c");
    EXPECT_EQ(l.get(l.getSize() - 1), "c");
    l.insertAfter("a", "b");
    EXPECT_EQ(l.toText(), "a b c");
    EXPECT_EXIT(l.insertAfter("z", "y"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(FListTest, DelHead) {
    FList l;
    l.pushTail("a");
    l.pushTail("b");
    EXPECT_EQ(l.delHead(), "a");
    EXPECT_EQ(l.delHead(), "b");
    EXPECT_EXIT(l.delHead(), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(FListTest, DelTail) {
    FList l;
    l.pushTail("a");
    l.pushTail("b");
    EXPECT_EQ(l.delTail(), "b");
    EXPECT_EQ(l.get(l.getSize() - 1), "a");
    l.delTail();
    EXPECT_EXIT(l.delTail(), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(FListTest, DelBefore) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.delBefore("c"), "b");
    EXPECT_EQ(l.delBefore("c"), "a");
    EXPECT_EXIT(l.delBefore("c"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(FListTest, DelAfter) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.delAfter("a"), "b");
    EXPECT_EQ(l.delAfter("a"), "c");
    EXPECT_EXIT(l.delAfter("a"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(FListTest, DelValue) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.delValue("b"), "b");
    EXPECT_EQ(l.toText(), "a c");
    EXPECT_EXIT(l.delValue("z"), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(FListTest, Find) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.find("a"), 0);
    EXPECT_EQ(l.find("c"), 2);
    EXPECT_EQ(l.find("z"), -1);
    l.clear();
}

TEST(FListTest, Get) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    EXPECT_EQ(l.get(0), "a");
    EXPECT_EQ(l.get(2), "c");
    EXPECT_EXIT(l.get(3), ::testing::ExitedWithCode(1), "");
    l.clear();
}

TEST(FListTest, Print) {
    FList l;
    EXPECT_EQ(l.print(), "(пусто)");
    l.pushTail("a");
    EXPECT_EQ(l.print(), "a");
    l.pushTail("b");
    EXPECT_EQ(l.print(), "a -> b");
    l.clear();
}

TEST(FListTest, PrintReverse) {
    FList l;
    EXPECT_EQ(l.printReverse(), "(пусто)");
    l.pushTail("a");
    EXPECT_EQ(l.printReverse(), "a");
    l.pushTail("b");
    EXPECT_EQ(l.printReverse(), "b -> a");
    l.clear();
}

TEST(FListTest, ToText) {
    FList l;
    EXPECT_EQ(l.toText(), "");
    l.pushTail("a");
    EXPECT_EQ(l.toText(), "a");
    l.pushTail("b");
    EXPECT_EQ(l.toText(), "a b");
    l.clear();
}

TEST(FListTest, Free) {
    FList l;
    for (string v : {"a", "b", "c"}) l.pushTail(v);
    l.clear();
    EXPECT_EQ(l.toText(), "");
    EXPECT_EQ(l.print(), "(пусто)");
    EXPECT_EQ(l.getSize(), 0);
}

TEST(FListTest, Command) {
    FList l;
    l.command("FPUSH", {"b"});
    l.command("FPUSHHEAD", {"a"});
    l.command("FPUSHTAIL", {"d"});
    l.command("FINSERTBEFORE", {"d", "c"});
    l.command("FINSERTAFTER", {"d", "e"});
    EXPECT_EQ(l.command("FPRINTREV", {}), "e -> d -> c -> b -> a");
    l.command("FDELBEFORE", {"c"});
    l.command("FDELAFTER", {"c"});
    l.command("FDELHEAD", {});
    l.command("FDELTAIL", {});
    EXPECT_EQ(l.command("FFIND", {"c"}), "0");
    l.command("FGET", {"0"});
    l.command("FDEL", {"c"});
    EXPECT_EXIT(l.command("FFOO", {}), ::testing::ExitedWithCode(1), "");
    l.clear();
}
