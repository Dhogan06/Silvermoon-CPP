#include <gtest/gtest.h>

#include "entity/entity.hpp"

TEST(Entity, Initial) 
{
    class TestEntity : public Entity
    {
       public:
        TestEntity(float x, float y) : Entity(x, y) {}
        ~TestEntity() = default;
        void update(double deltaTime) override
        {

        }
        void render(SDL_Renderer* renderer) override
        {

        }
    };
    TestEntity testEntity(100, 100);
    EntityTransform et = testEntity.getTransform();

    EXPECT_EQ(et.x, 100);
    EXPECT_EQ(et.y, 100);
    EXPECT_EQ(et.w, 32);
    EXPECT_EQ(et.h, 32);
    EXPECT_EQ(et.vel.x, 0);
    EXPECT_EQ(et.vel.x, 0);
}