#include <gtest/gtest.h>
#include "queue.h"

TEST(QueueTest, Push) {
    Queue q;
    q.push("a");
    EXPECT_EQ(q.toText(), "a");
    q.push("b");
    EXPECT_EQ(q.print(), "начало - a | b - конец");
    EXPECT_EQ(q.toText(), "a b");
    q.clear();
}

TEST(QueueTest, Pop) {
    Queue q;
    q.push("a");
    q.push("b");
    EXPECT_EQ(q.pop(), "a");
    EXPECT_EQ(q.pop(), "b");
    EXPECT_EXIT(q.pop(), ::testing::ExitedWithCode(1), "");
}

TEST(QueueTest, Print) {
    Queue q;
    EXPECT_EQ(q.print(), "(пусто)");
    q.push("a");
    EXPECT_EQ(q.print(), "начало - a - конец");
    q.push("b");
    EXPECT_EQ(q.print(), "начало - a | b - конец");
    q.clear();
}

TEST(QueueTest, ToText) {
    Queue q;
    EXPECT_EQ(q.toText(), "");
    q.push("a");
    EXPECT_EQ(q.toText(), "a");
    q.push("b");
    EXPECT_EQ(q.toText(), "a b");
    q.clear();
}

TEST(QueueTest, Free) {
    Queue q;
    q.push("a");
    q.push("b");
    q.clear();
    EXPECT_TRUE(q.isEmpty());
    EXPECT_EQ(q.toText(), "");
    EXPECT_EQ(q.print(), "(пусто)");
}

TEST(QueueTest, Command) {
    Queue q;
    EXPECT_EQ(q.command("QPUSH", {"a"}), "a");
    EXPECT_EQ(q.command("QPOP", {}), "a");
    EXPECT_EXIT(q.command("QFOO", {}), ::testing::ExitedWithCode(1), "");
}
