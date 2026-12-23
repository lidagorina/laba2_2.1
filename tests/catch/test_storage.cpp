#include <catch2/catch_test_macros.hpp>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include "../helpers.h"
#include "storage.h"

TEST_CASE("Storage WriteBinary", "[storage]") {
    writeBinary("t1.bin", {{"STACK", "st", "a"}});
    ifstream file("t1.bin", ios::binary | ios::ate);
    REQUIRE(int(file.tellg()) == 4 + 4 + 5 + 4 + 2 + 4 + 1);
    writeBinary("t1.bin", {});
    ifstream empty("t1.bin", ios::binary | ios::ate);
    REQUIRE(int(empty.tellg()) == 0);
    writeBinary("t1.bin", {{"HASH", "h", "ключ", "значение"}});
    REQUIRE(readBinary("t1.bin")[0][3] == "значение");
    remove("t1.bin");
}

TEST_CASE("Storage ReadBinary", "[storage]") {
    writeBinary("t2.bin", {{"ARRAY", "a", "1", "2"}, {"STACK", "s"}});
    vector<vector<string>> rows = readBinary("t2.bin");
    REQUIRE(rows.size() == 2u);
    REQUIRE(rows[0][3] == "2");
    REQUIRE(readBinary("no_such_file.bin").empty());
    remove("t2.bin");
}

TEST_CASE("Storage BrokenFile", "[storage]") {
    {
        ofstream file("t3.bin", ios::binary);
        uint32_t count = 3;
        file.write((const char*)&count, sizeof(count));
    }
    REQUIRE(exitsWithError([&] { readBinary("t3.bin"); }));
    {
        ofstream file("t3.bin", ios::binary);
        uint32_t count = 1, len = 10;
        file.write((const char*)&count, sizeof(count));
        file.write((const char*)&len, sizeof(len));
        file.write("abc", 3);
    }
    REQUIRE(exitsWithError([&] { readBinary("t3.bin"); }));
    writeBinary("t3.bin", {{"OK"}});
    REQUIRE(readBinary("t3.bin")[0][0] == "OK");
    remove("t3.bin");
}
