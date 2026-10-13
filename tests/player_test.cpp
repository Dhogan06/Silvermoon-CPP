#include "entity/player.hpp"

#include <gtest/gtest.h>

#include "entity/entity.hpp"

TEST(
	PlayerTest,
	Initial)
{
	Player player(100, 100);

	EntityTransform et = player.getTransform();
	EXPECT_EQ(et.x, 100);
	EXPECT_EQ(et.y, 100);
}