#include <gtest/gtest.h>

#include "entity.hpp"
#include "player.hpp"

TEST(PlayerTest, Initial) {
    Player player(100, 100);

    EntityTransform et = player.getTransform();
    EXPECT_EQ(et.x, 100);
    EXPECT_EQ(et.y, 100);
}