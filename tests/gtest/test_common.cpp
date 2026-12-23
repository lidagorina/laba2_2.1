#include <gtest/gtest.h>
#include "common.h"

TEST(CommonTest, ToIndex) {
    EXPECT_EQ(toIndex("0"), 0);
    EXPECT_EQ(toIndex("125"), 125);
    EXPECT_EXIT(toIndex("12a"), ::testing::ExitedWithCode(1), "");
}

TEST(CommonTest, NeedArgs) {
    EXPECT_EXIT({ needArgs({"a"}, 1, ""); exit(0); }, ::testing::ExitedWithCode(0), "");
    EXPECT_EXIT(needArgs({}, 1, "КОМАНДА имя значение"), ::testing::ExitedWithCode(1), "");
    EXPECT_EXIT(needArgs({"a", "b"}, 1, "КОМАНДА имя значение"), ::testing::ExitedWithCode(1), "");
}

TEST(CommonTest, Error) {
    EXPECT_EXIT(error("проверка"), ::testing::ExitedWithCode(1), "");
    EXPECT_EXIT(error(""), ::testing::ExitedWithCode(1), "");
    EXPECT_EXIT(toIndex(""), ::testing::ExitedWithCode(1), "");
}
