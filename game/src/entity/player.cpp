#include "entity/player.hpp"

#include <SDL3/SDL_keycode.h>

#include <memory>
#include <utility>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "game_engine.hpp"
#include "util/names.hpp"
#include "util/vector2.hpp"

enum Direction
{
	Up,
	Down,
	Left,
	Right,
};

struct
{
	bool up;
	bool down;
	bool left;
	bool right;
} keydowns;

// bool canMove(
// 	double deltaTime,
// 	Direction direction,
// 	Rect *rect,
// 	Vector2 *speed)
// {
// 	if (direction == Up && rect->y - speed->y * deltaTime < 0) return false;
// 	if (direction == Down && rect->y + rect->h + speed->y * deltaTime > worldBounds->h) return false;
// 	if (direction == Left && rect->x - speed->x * deltaTime < 0) return false;
// 	if (direction == Right && rect->x + rect->w + speed->x * deltaTime > worldBounds->w) return false;
// 	return true;
// }

void move(
	double deltaTime,
	Direction direction,
	Rect *rect,
	Vector2 *speed)
{
	// if (!canMove(deltaTime, direction, rect, speed)) return;
	switch (direction)
	{
		case Up:
		{
			rect->y -= speed->y * deltaTime;
			break;
		}
		case Down:
		{
			rect->y += speed->y * deltaTime;
			break;
		}
		case Left:
		{
			rect->x -= speed->x * deltaTime;
			break;
		}
		case Right:
		{
			rect->x += speed->x * deltaTime;
			break;
		}
	}
}

void loadKeybinds()
{
	GameEngine &ge = GameEngine::get();
	KeybindHandler *kbh = ge.getKeybindHandler();

	KeybindHandler::Keybind upKey;
	upKey.key = SDLK_W;
	upKey.onKeyDown = []() { keydowns.up = true; };
	upKey.onKeyUp = []() { keydowns.up = false; };
	kbh->addKeybind(std::make_unique<KeybindHandler::Keybind>(std::move(upKey)));

	KeybindHandler::Keybind downKey;
	downKey.key = SDLK_S;
	downKey.onKeyDown = []() { keydowns.down = true; };
	downKey.onKeyUp = []() { keydowns.down = false; };
	kbh->addKeybind(std::make_unique<KeybindHandler::Keybind>(std::move(downKey)));

	KeybindHandler::Keybind leftKey;
	leftKey.key = SDLK_A;
	leftKey.onKeyDown = []() { keydowns.left = true; };
	leftKey.onKeyUp = []() { keydowns.left = false; };
	kbh->addKeybind(std::make_unique<KeybindHandler::Keybind>(std::move(leftKey)));

	KeybindHandler::Keybind rightKey;
	rightKey.key = SDLK_D;
	rightKey.onKeyDown = []() { keydowns.right = true; };
	rightKey.onKeyUp = []() { keydowns.right = false; };
	kbh->addKeybind(std::make_unique<KeybindHandler::Keybind>(std::move(rightKey)));
}

Player::Player() : Entity(PLAYER_N)
{
	addComponent(std::make_unique<Transform>(this));
	Transform *transform = getComponent<Transform>();
	transform->setRect({0, 0, 32, 32});
	transform->setSpeed({100, 100});
}

void Player::load()
{
	Entity::load();
	GameEngine &ge = GameEngine::get();

	// Set player as rendering referance for scrolling world (Camera).
	float x, y; 
	int w, h;
	ge.getWindowSize(&w, &h);
	Rect *rect = getComponent<Transform>()->getRect();

	x = (float)w / 2 - rect->w / 2;
	y = (float)h / 2 - rect->h / 2;

	getParentLayer()->setRenderReference(rect);
	getParentLayer()->setRenderOffset({x, y});
	loadKeybinds();
}

void Player::unload()
{
	Entity::unload();
	GameEngine &ge = GameEngine::get();
	// NOTE: SDLK is okay for now, no reason to make a struct for keys.
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_W));
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_S));
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_A));
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_D));
}

void Player::update(double deltaTime)
{
	Entity::update(deltaTime);
	GameEngine &ge = GameEngine::get();
	Transform *transform = getComponent<Transform>();
	Rect *rect = transform->getRect();
	Vector2 *speed = transform->getSpeed();

	int windowWidth, windowHeight;
	ge.getWindowSize(&windowWidth, &windowHeight);

	if (keydowns.up) move(deltaTime, Up, rect, speed);
	else if (keydowns.down) move(deltaTime, Down, rect, speed);
	else if (keydowns.left) move(deltaTime, Left, rect, speed);
	else if (keydowns.right) move(deltaTime, Right, rect, speed);
}

void Player::render()
{
	Entity::render();
	GameEngine &ge = GameEngine::get();
	Rect *rect = getComponent<Transform>()->getRect();
	RenderHandler::RenderJob job;
	job.rect.x = rect->x;
	job.rect.y = rect->y;
	job.rect.w = rect->w;
	job.rect.h = rect->h;
	job.sprite = Color{ 255, 0, 0, 255 };
	job.parentLayer = getParentLayer();
	ge.getRenderHandler()->registerJob(job);
}