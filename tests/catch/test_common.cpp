#include <catch2/catch_test_macros.hpp>
#include "../helpers.h"
#include "common.h"

TEST_CASE("Common ToIndex", "[common]") {
    REQUIRE(toIndex("0") == 0);
    REQUIRE(toIndex("125") == 125);
    REQUIRE(exitsWithError([&] { toIndex("12a"); }));
}

TEST_CASE("Common NeedArgs", "[common]") {
    REQUIRE_FALSE(exitsWithError([&] { needArgs({"a"}, 1, ""); }));
    REQUIRE(exitsWithError([&] { needArgs({}, 1, "КОМАНДА имя значение"); }));
    REQUIRE(exitsWithError([&] { needArgs({"a", "b"}, 1, "КОМАНДА имя значение"); }));
}

TEST_CASE("Common Error", "[common]") {
    REQUIRE(exitsWithError([&] { error("проверка"); }));
    REQUIRE(exitsWithError([&] { error(""); }));
    REQUIRE(exitsWithError([&] { toIndex(""); }));
}
