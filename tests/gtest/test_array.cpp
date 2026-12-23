#include <gtest/gtest.h>
#include "array.h"

TEST(ArrayTest, Push) {
    Array a;
    a.push("a");
    EXPECT_EQ(a.getSize(), 1);
    for (int i = 0; i < 9; i++) a.push("x");
    EXPECT_EQ(a.getSize(), 10);
    EXPECT_EQ(a.getCapacity(), 16);
    a.clear();
}

TEST(ArrayTest, Insert) {
    Array a;
    a.insert(0, "b");
    a.insert(0, "a");
    EXPECT_EQ(a.toText(), "a b");
    a.insert(2, "c");
    EXPECT_EQ(a.toText(), "a b c");
    EXPECT_EXIT(a.insert(5, "x"), ::testing::ExitedWithCode(1), "");
    a.clear();
}

TEST(ArrayTest, Get) {
    Array a;
    a.push("a");
    a.push("b");
    EXPECT_EQ(a.get(0), "a");
    EXPECT_EQ(a.get(1), "b");
    EXPECT_EXIT(a.get(2), ::testing::ExitedWithCode(1), "");
    a.clear();
}

TEST(ArrayTest, Set) {
    Array a;
    a.push("a");
    a.set(0, "z");
    EXPECT_EQ(a.get(0), "z");
    EXPECT_EQ(a.getSize(), 1);
    EXPECT_EXIT(a.set(1, "x"), ::testing::ExitedWithCode(1), "");
    a.clear();
}

TEST(ArrayTest, Delete) {
    Array a;
    for (string v : {"a", "b", "c"}) a.push(v);
    EXPECT_EQ(a.remove(1), "b");
    EXPECT_EQ(a.toText(), "a c");
    EXPECT_EXIT(a.remove(2), ::testing::ExitedWithCode(1), "");
    a.clear();
}

TEST(ArrayTest, Print) {
    Array a;
    EXPECT_EQ(a.print(), "[] - красивый вывод");
    a.push("a");
    EXPECT_EQ(a.print(), "[a] - красивый вывод");
    a.push("b");
    EXPECT_EQ(a.print(), "[a, b] - красивый вывод");
    a.clear();
}

TEST(ArrayTest, ToText) {
    Array a;
    EXPECT_EQ(a.toText(), "");
    a.push("a");
    EXPECT_EQ(a.toText(), "a");
    a.push("b");
    EXPECT_EQ(a.toText(), "a b");
    a.clear();
}

TEST(ArrayTest, Free) {
    Array a;
    a.push("a");
    a.clear();
    EXPECT_EQ(a.getSize(), 0);
    EXPECT_TRUE(a.getCapacity() == 0);
    a.push("b");
    EXPECT_EQ(a.get(0), "b");
    a.clear();
}

TEST(ArrayTest, Command) {
    Array a;
    EXPECT_EQ(a.command("MCREATE", {}), "OK - создали");
    a.command("MPUSH", {"x"});
    a.command("MINSERT", {"0", "y"});
    a.command("MSET", {"1", "z"});
    EXPECT_EQ(a.command("MGET", {"1"}), "z");
    a.command("MDEL", {"0"});
    EXPECT_EQ(a.command("MLEN", {}), "1");
    EXPECT_EXIT(a.command("MFOO", {}), ::testing::ExitedWithCode(1), "");
    a.clear();
}
