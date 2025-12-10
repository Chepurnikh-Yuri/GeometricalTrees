#include <gtest/gtest.h>
#include "sum.hpp"

TEST(Build, Sum)
{
    EXPECT_EQ(sum(1, 2), 3);
}