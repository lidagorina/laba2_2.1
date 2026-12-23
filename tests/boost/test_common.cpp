#include <boost/test/unit_test.hpp>
#include "../helpers.h"
#include "common.h"

BOOST_AUTO_TEST_SUITE(CommonSuite)

BOOST_AUTO_TEST_CASE(ToIndex) {
    BOOST_TEST(toIndex("0") == 0);
    BOOST_TEST(toIndex("125") == 125);
    BOOST_TEST(exitsWithError([&] { toIndex("12a"); }));
}

BOOST_AUTO_TEST_CASE(NeedArgs) {
    BOOST_TEST(!exitsWithError([&] { needArgs({"a"}, 1, ""); }));
    BOOST_TEST(exitsWithError([&] { needArgs({}, 1, "КОМАНДА имя значение"); }));
    BOOST_TEST(exitsWithError([&] { needArgs({"a", "b"}, 1, "КОМАНДА имя значение"); }));
}

BOOST_AUTO_TEST_CASE(Error) {
    BOOST_TEST(exitsWithError([&] { error("проверка"); }));
    BOOST_TEST(exitsWithError([&] { error(""); }));
    BOOST_TEST(exitsWithError([&] { toIndex(""); }));
}

BOOST_AUTO_TEST_SUITE_END()
