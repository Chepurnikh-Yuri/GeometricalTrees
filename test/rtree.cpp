#include <gtest/gtest.h>
#include "rtree.hpp"

class RTreeTest : public testing::Test
{
protected:
    RTree<int, 2>::Rect r1 { 2, 10, 7, 3 };
    RTree<int, 2>::Rect r2 { 5, 11, 9, 8 };
};

TEST_F(RTreeTest, RectArea)
{
    EXPECT_EQ(r1.area(), 35);
    EXPECT_EQ(r2.area(), 12);
}

TEST_F(RTreeTest, RectIntersects)
{
    EXPECT_TRUE(r1.isIntersects(r2));
}

TEST_F(RTreeTest, RectContains)
{
    EXPECT_FALSE(r1.contains(r2));
}

TEST_F(RTreeTest, EnlargeToContain)
{
    auto r1_cpy = r1;
    r1_cpy.enlargeToContain(r2);

    EXPECT_EQ(r1_cpy.getMaxX(), 9);
    EXPECT_EQ(r1_cpy.getMaxY(), 11);
    EXPECT_EQ(r1_cpy.getMinX(), 2);
    EXPECT_EQ(r1_cpy.getMinY(), 3);
}

TEST_F(RTreeTest, RectBounding)
{
    auto mbr = RTree<int, 2>::Rect::bounding(r1, r2);

    EXPECT_EQ(mbr.getMaxX(), 9);
    EXPECT_EQ(mbr.getMaxY(), 11);
    EXPECT_EQ(mbr.getMinX(), 2);
    EXPECT_EQ(mbr.getMinY(), 3);
}

TEST_F(RTreeTest, RectEnlargementNeeded)
{
    EXPECT_EQ(r1.enlargementNeeded(r2), 21);
}

TEST_F(RTreeTest, RectOverlapArea)
{
    EXPECT_EQ(r1.overlapArea(r2), 4);
}

