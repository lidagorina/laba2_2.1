#include <gtest/gtest.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include "storage.h"

TEST(StorageTest, WriteBinary) {
    writeBinary("t1.bin", {{"STACK", "st", "a"}});
    ifstream file("t1.bin", ios::binary | ios::ate);
    EXPECT_EQ(int(file.tellg()), 4 + 4 + 5 + 4 + 2 + 4 + 1);
    writeBinary("t1.bin", {});
    ifstream empty("t1.bin", ios::binary | ios::ate);
    EXPECT_EQ(int(empty.tellg()), 0);
    writeBinary("t1.bin", {{"HASH", "h", "ключ", "значение"}});
    EXPECT_EQ(readBinary("t1.bin")[0][3], "значение");
    remove("t1.bin");
}

TEST(StorageTest, ReadBinary) {
    writeBinary("t2.bin", {{"ARRAY", "a", "1", "2"}, {"STACK", "s"}});
    vector<vector<string>> rows = readBinary("t2.bin");
    EXPECT_EQ(rows.size(), 2u);
    EXPECT_EQ(rows[0][3], "2");
    EXPECT_TRUE(readBinary("no_such_file.bin").empty());
    remove("t2.bin");
}

TEST(StorageTest, BrokenFile) {
    {
        ofstream file("t3.bin", ios::binary);
        uint32_t count = 3;
        file.write((const char*)&count, sizeof(count));
    }
    EXPECT_EXIT(readBinary("t3.bin"), ::testing::ExitedWithCode(1), "");
    {
        ofstream file("t3.bin", ios::binary);
        uint32_t count = 1, len = 10;
        file.write((const char*)&count, sizeof(count));
        file.write((const char*)&len, sizeof(len));
        file.write("abc", 3);
    }
    EXPECT_EXIT(readBinary("t3.bin"), ::testing::ExitedWithCode(1), "");
    writeBinary("t3.bin", {{"OK"}});
    EXPECT_EQ(readBinary("t3.bin")[0][0], "OK");
    remove("t3.bin");
}
