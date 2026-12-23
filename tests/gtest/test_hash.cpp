#include <gtest/gtest.h>
#include "hash.h"

TEST(HashTest, Set) {
    Hash h;
    h.set("a", "1");
    EXPECT_EQ(h.get("a"), "1");
    h.set("a", "2");
    EXPECT_EQ(h.get("a"), "2");
    EXPECT_EXIT(h.set("", "x"), ::testing::ExitedWithCode(1), "");
    h.clear();
}

TEST(HashTest, Rehash) {
    Hash h;
    for (int i = 0; i < 100; i++) h.set("k" + to_string(i), to_string(i));
    EXPECT_EQ(h.getSize(), 100);
    EXPECT_TRUE(h.getCapacity() >= 100);
    EXPECT_EQ(h.get("k77"), "77");
    h.clear();
}

TEST(HashTest, Get) {
    Hash h;
    h.set("name", "Alice");
    h.set("city", "Nsk");
    EXPECT_EQ(h.get("name"), "Alice");
    EXPECT_EQ(h.get("city"), "Nsk");
    EXPECT_EXIT(h.get("age"), ::testing::ExitedWithCode(1), "");
    h.clear();
}

TEST(HashTest, Contains) {
    Hash h;
    EXPECT_FALSE(h.contains("a"));
    h.set("a", "1");
    EXPECT_TRUE(h.contains("a"));
    EXPECT_FALSE(h.contains("b"));
    h.clear();
}

TEST(HashTest, Delete) {
    Hash h;
    EXPECT_EXIT(h.remove("a"), ::testing::ExitedWithCode(1), "");
    h.set("a", "1");
    EXPECT_EQ(h.remove("a"), "1");
    EXPECT_FALSE(h.contains("a"));
    h.clear();
}

TEST(HashTest, DeleteChain) {
    Hash h;
    for (int i = 0; i < 20; i++) h.set("k" + to_string(i), to_string(i));
    EXPECT_EXIT(h.remove("nokey"), ::testing::ExitedWithCode(1), "");
    for (int i = 19; i >= 0; i--) h.remove("k" + to_string(i));
    EXPECT_EQ(h.getSize(), 0);
    EXPECT_FALSE(h.contains("k5"));
    h.clear();
}

TEST(HashTest, Size) {
    Hash h;
    EXPECT_EQ(h.getSize(), 0);
    h.set("a", "1");
    h.set("a", "2");
    EXPECT_EQ(h.getSize(), 1);
    h.set("b", "3");
    EXPECT_EQ(h.getSize(), 2);
    h.clear();
}

TEST(HashTest, Print) {
    Hash h;
    EXPECT_EQ(h.print(), "{}");
    h.set("a", "1");
    EXPECT_EQ(h.print(), "{a: 1}");
    h.set("b", "2");
    EXPECT_EQ(h.print().size(), 12u);
    h.clear();
}

TEST(HashTest, ToText) {
    Hash h;
    EXPECT_EQ(h.toText(), "");
    h.set("a", "1");
    EXPECT_EQ(h.toText(), "a 1");
    h.set("b", "2");
    EXPECT_EQ(h.toText().size(), 7u);
    h.clear();
}

TEST(HashTest, Free) {
    Hash h;
    h.set("a", "1");
    h.clear();
    EXPECT_TRUE(h.getCapacity() == 0);
    EXPECT_EQ(h.getSize(), 0);
    EXPECT_FALSE(h.contains("a"));
}

TEST(HashTest, Command) {
    Hash h;
    EXPECT_EQ(h.command("HCREATE", {}), "OK - создали");
    h.command("HSET", {"x", "10"});
    EXPECT_EQ(h.command("HGET", {"x"}), "10");
    EXPECT_EQ(h.command("HCONTAINS", {"x"}), "TRUE");
    EXPECT_EQ(h.command("HCONTAINS", {"y"}), "FALSE");
    EXPECT_EQ(h.command("HSIZE", {}), "1");
    EXPECT_EQ(h.command("HPRINT", {}), "{x: 10}");
    EXPECT_EQ(h.command("HTOTEXT", {}), "x 10");
    EXPECT_EQ(h.command("HDEL", {"x"}), "10");
    EXPECT_EXIT(h.command("HFOO", {}), ::testing::ExitedWithCode(1), "");
    h.clear();
}
