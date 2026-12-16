#include <gtest/gtest.h>

#include <vector>

#include "util/identity.hpp"
#include "util/rect.hpp"
#include "util/vector2.hpp"

TEST(Vector2, Addition)
{
    Vector2 a{ 1, 2 };
    Vector2 b{ 3, 4 };
    Vector2 c = a + b;
    EXPECT_FLOAT_EQ(c.x, 4);
    EXPECT_FLOAT_EQ(c.y, 6);
}

TEST(Rect, OverlappingRectsIntersect)
{
    Rect a{ 0, 0, 10, 10 };
    Rect b{ 5, 5, 10, 10 };
    EXPECT_TRUE(a.intersects(&b));
}

TEST(Rect, SeparatedRectsDoNotIntersect)
{
    Rect a{ 0, 0, 10, 10 };
    Rect b{ 50, 50, 10, 10 };
    EXPECT_FALSE(a.intersects(&b));
}

TEST(Identity, FindsFirstWithName)
{
    std::vector<Identity> items(2);
    items[0].name = "a";
    items[1].name = "b";

    auto it = getFirstWithName(items.begin(), items.end(), "b");
    ASSERT_NE(it, items.end());
    EXPECT_EQ(it->name, "b");
}