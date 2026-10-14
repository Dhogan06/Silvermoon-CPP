#include <gtest/gtest.h>

#include "entity/player.hpp"
#include "entity/entity.hpp"

TEST(
	PlayerTest,
	Initial)
{
	Player player(100, 100);

	/*
	Test if player was created correctly
	*/
	
	EntityTransform et = player.getTransform();
	EXPECT_EQ(et.x, 100);
	EXPECT_EQ(et.y, 100);
	EXPECT_EQ(et.w, 32);
	EXPECT_EQ(et.h, 32);
	EXPECT_EQ(et.vel.x, 0);
	EXPECT_EQ(et.vel.y, 0);
}