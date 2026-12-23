#include <gtest/gtest.h>
#include "tree.h"

TEST(TreeTest, Insert) {
    Tree t;
    t.insert("A");
    EXPECT_EQ(t.toText(), "A");
    t.insert("B");
    t.insert("C");
    EXPECT_EQ(t.toText(), "A B C");
    EXPECT_EXIT(t.insert("#"), ::testing::ExitedWithCode(1), "");
    t.clear();
}

TEST(TreeTest, InsertAt) {
    Tree t;
    t.insertAt(0, "A");
    t.insertAt(2, "C");
    EXPECT_EQ(t.toText(), "A # C");
    EXPECT_EXIT(t.insertAt(0, "X"), ::testing::ExitedWithCode(1), "");
    EXPECT_EXIT(t.insertAt(13, "X"), ::testing::ExitedWithCode(1), "");
    t.clear();
}

TEST(TreeTest, Contains) {
    Tree t;
    EXPECT_FALSE(t.contains("A"));
    t.insert("A");
    t.insert("B");
    EXPECT_TRUE(t.contains("B"));
    EXPECT_FALSE(t.contains("Z"));
    t.clear();
}

TEST(TreeTest, IsComplete) {
    Tree t;
    EXPECT_TRUE(t.isComplete());
    t.load({"A", "B", "C", "#", "E"});
    EXPECT_FALSE(t.isComplete());
    t.insert("D");
    EXPECT_TRUE(t.isComplete());
    t.clear();
}

TEST(TreeTest, IsFull) {
    Tree t;
    t.insert("A");
    EXPECT_TRUE(t.isFull());
    t.insert("B");
    EXPECT_FALSE(t.isFull());
    t.insert("C");
    EXPECT_TRUE(t.isFull());
    t.clear();
}

TEST(TreeTest, DrawUpright) {
    Tree t;
    EXPECT_EQ(t.drawUpright(), "(пусто)");
    t.load({"1", "2", "3"});
    EXPECT_TRUE(t.drawUpright().find('/') != string::npos);
    EXPECT_TRUE(t.drawUpright().find('\\') != string::npos);
    t.clear();
}

TEST(TreeTest, Print) {
    Tree t;
    EXPECT_EQ(t.print(), "(пусто)");
    t.load({"1", "2", "3"});
    EXPECT_EQ(t.print().find("1 [0]"), 0u);
    EXPECT_TRUE(t.print().find("По уровням: 1 2 3") != string::npos);
    t.clear();
}

TEST(TreeTest, ToText) {
    Tree t;
    EXPECT_EQ(t.toText(), "");
    t.insert("A");
    EXPECT_EQ(t.toText(), "A");
    t.insertAt(2, "C");
    EXPECT_EQ(t.toText(), "A # C");
    t.clear();
}

TEST(TreeTest, Load) {
    Tree t;
    t.load({"A", "B", "C", "#", "E"});
    EXPECT_EQ(t.toText(), "A B C # E");
    EXPECT_TRUE(t.contains("E"));
    EXPECT_EXIT(t.load({"X"}), ::testing::ExitedWithCode(1), "");
    t.clear();
}

TEST(TreeTest, Free) {
    Tree t;
    t.clear();
    EXPECT_TRUE(t.isEmpty());
    t.load({"A", "B", "C"});
    t.clear();
    EXPECT_TRUE(t.isEmpty());
    EXPECT_EQ(t.toText(), "");
}

TEST(TreeTest, Command) {
    Tree t;
    t.command("TINSERT", {"10"});
    t.command("TINSERTAT", {"1", "20"});
    EXPECT_EQ(t.command("TGET", {"20"}), "TRUE");
    t.command("TISCOMPLETE", {});
    t.command("TISFULL", {});
    t.command("TDRAW", {});
    EXPECT_EQ(t.command("TGET", {"99"}), "FALSE");
    EXPECT_EXIT(t.command("TFOO", {}), ::testing::ExitedWithCode(1), "");
    t.clear();
}
