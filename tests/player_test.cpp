#include "entity/player.hpp"

#include <gtest/gtest.h>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"

TEST(
	PlayerTest,
	Initial)
{
	Player player;

	/*
	Test if player was created correctly
	*/

	// TransformData dt = player->get();
	// EXPECT_EQ(dt.x, 100);
	// EXPECT_EQ(dt.y, 100);
	// EXPECT_EQ(dt.w, 32);
	// EXPECT_EQ(dt.h, 32);
}