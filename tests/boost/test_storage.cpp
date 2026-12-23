#include <boost/test/unit_test.hpp>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include "../helpers.h"
#include "storage.h"

BOOST_AUTO_TEST_SUITE(StorageSuite)

BOOST_AUTO_TEST_CASE(WriteBinary) {
    writeBinary("t1.bin", {{"STACK", "st", "a"}});
    ifstream file("t1.bin", ios::binary | ios::ate);
    BOOST_TEST(int(file.tellg()) == 4 + 4 + 5 + 4 + 2 + 4 + 1);
    writeBinary("t1.bin", {});
    ifstream empty("t1.bin", ios::binary | ios::ate);
    BOOST_TEST(int(empty.tellg()) == 0);
    writeBinary("t1.bin", {{"HASH", "h", "ключ", "значение"}});
    BOOST_TEST(readBinary("t1.bin")[0][3] == "значение");
    remove("t1.bin");
}

BOOST_AUTO_TEST_CASE(ReadBinary) {
    writeBinary("t2.bin", {{"ARRAY", "a", "1", "2"}, {"STACK", "s"}});
    vector<vector<string>> rows = readBinary("t2.bin");
    BOOST_TEST(rows.size() == 2u);
    BOOST_TEST(rows[0][3] == "2");
    BOOST_TEST(readBinary("no_such_file.bin").empty());
    remove("t2.bin");
}

BOOST_AUTO_TEST_CASE(BrokenFile) {
    {
        ofstream file("t3.bin", ios::binary);
        uint32_t count = 3;
        file.write((const char*)&count, sizeof(count));
    }
    BOOST_TEST(exitsWithError([&] { readBinary("t3.bin"); }));
    {
        ofstream file("t3.bin", ios::binary);
        uint32_t count = 1, len = 10;
        file.write((const char*)&count, sizeof(count));
        file.write((const char*)&len, sizeof(len));
        file.write("abc", 3);
    }
    BOOST_TEST(exitsWithError([&] { readBinary("t3.bin"); }));
    writeBinary("t3.bin", {{"OK"}});
    BOOST_TEST(readBinary("t3.bin")[0][0] == "OK");
    remove("t3.bin");
}

BOOST_AUTO_TEST_SUITE_END()
