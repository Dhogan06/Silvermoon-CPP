#include <gtest/gtest.h>

#include <gtest/gtest.h>

#include "entity/component/transform.hpp"
#include "entity/player.hpp"
#include "util/names.hpp"

TEST(Player, HasPlayerName)
{
    Player player;
    EXPECT_EQ(player.name, PLAYER_N);
}

TEST(Player, StartsWithTransformComponent)
{
    Player player;
    EXPECT_NE(player.getComponent<Transform>(), nullptr);
}

TEST(Player, DefaultSizeAndSpeed)
{
    Player player;
    Transform *t = player.getComponent<Transform>();
    ASSERT_NE(t, nullptr);

    EXPECT_FLOAT_EQ(t->getRect()->w, 32);
    EXPECT_FLOAT_EQ(t->getRect()->h, 32);
    EXPECT_FLOAT_EQ(t->getSpeed()->x, 100);
    EXPECT_FLOAT_EQ(t->getSpeed()->y, 100);
}