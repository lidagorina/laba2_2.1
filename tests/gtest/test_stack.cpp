#include <gtest/gtest.h>
#include "stack.h"

TEST(StackTest, Push) {
    Stack s;
    s.push("a");
    EXPECT_EQ(s.toText(), "a");
    s.push("b");
    EXPECT_FALSE(s.isEmpty());
    EXPECT_EQ(s.toText(), "b a");
    s.clear();
}

TEST(StackTest, Pop) {
    Stack s;
    s.push("a");
    s.push("b");
    EXPECT_EQ(s.pop(), "b");
    EXPECT_EQ(s.pop(), "a");
    EXPECT_EXIT(s.pop(), ::testing::ExitedWithCode(1), "");
}

TEST(StackTest, Print) {
    Stack s;
    EXPECT_EQ(s.print(), "(пусто)");
    s.push("a");
    EXPECT_EQ(s.print(), "вершина - a");
    s.push("b");
    EXPECT_EQ(s.print(), "вершина - b | a");
    s.clear();
}

TEST(StackTest, ToText) {
    Stack s;
    EXPECT_EQ(s.toText(), "");
    s.push("a");
    EXPECT_EQ(s.toText(), "a");
    s.push("b");
    EXPECT_EQ(s.toText(), "b a");
    s.clear();
}

TEST(StackTest, Free) {
    Stack s;
    s.clear();
    EXPECT_TRUE(s.isEmpty());
    s.push("a");
    s.push("b");
    s.clear();
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.print(), "(пусто)");
}

TEST(StackTest, Command) {
    Stack s;
    EXPECT_EQ(s.command("SPUSH", {"a"}), "a");
    EXPECT_EQ(s.command("SPOP", {}), "a");
    EXPECT_EXIT(s.command("SFOO", {}), ::testing::ExitedWithCode(1), "");
}
