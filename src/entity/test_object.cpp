#include "entity/test_object.hpp"

#include <memory>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"

Color color{50, 155, 200, 255 };

void TestObject::load()
{
	addComponent(std::make_unique<Transform>(this));
	Transform *transform = getComponent<Transform>();
	transform->setRect({ 100, 100, 32, 32 });
}

void TestObject::unload() {}

void TestObject::update(double deltaTime) 
{
	Entity::update(deltaTime);
    GameEngine &ge = GameEngine::get();
    Player *player = (Player *)ge.getEntityHandler()->get(0);
    Transform *transform = getComponent<Transform>();
    Transform *playerTransform = player->getComponent<Transform>();
    if (transform->getRect()->intersects(playerTransform->getRect()))
    {
        color.r = 255;
    }
    else
    {
        color.r = 50;
    }
}

void TestObject::render()
{
    Entity::render();
	GameEngine &ge = GameEngine::get();
	Rect *rect = getComponent<Transform>()->getRect();
	RenderHandler::RenderJob job;
	job.rect.x = rect->x;
	job.rect.y = rect->y;
	job.rect.w = rect->w;
	job.rect.h = rect->h;
	job.sprite = color;
	job.parentLayer = getParentLayer();
	ge.getRenderHandler()->registerJob(job);
}