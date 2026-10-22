#include "entity/player.hpp"

#include <SDL3/SDL_keycode.h>

#include <memory>
#include <utility>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "game_engine.hpp"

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

bool canMove(
	Direction direction,
	TransformData dt,
	double deltaTime)
{
	auto *worldBounds = GameEngine::get().getRenderHandler()->getWorldBounds();
	if (direction == Up && dt.y - dt.speed * deltaTime < 0) return false;
	if (direction == Down && dt.y + dt.h + dt.speed * deltaTime > worldBounds->h) return false;
	if (direction == Left && dt.x - dt.speed * deltaTime < 0) return false;
	if (direction == Right && dt.x + dt.w + dt.speed * deltaTime > worldBounds->w) return false;
	return true;
}

void move(
	Direction direction,
	double deltaTime,
	TransformData dt)
{
	if (!canMove(direction, dt, deltaTime)) return;
	switch (direction)
	{
		case Up:
		{
			dt.y -= dt.speed * deltaTime;
			break;
		}
		case Down:
		{
			dt.y += dt.speed * deltaTime;
			break;
		}
		case Left:
		{
			dt.x -= dt.speed * deltaTime;
			break;
		}
		case Right:
		{
			dt.x += dt.speed * deltaTime;
			break;
		}
	}
}

void Player::load()
{
	GameEngine &ge = GameEngine::get();

	addComponent(std::make_unique<Transform>(this));

	// Set player as rendering referance for scrolling world (Camera).
	int x, y, w, h;
	ge.getWindowSize(&w, &h);

	TransformData td = getComponent<Transform>()->getTransformData();

	x = (float)w / 2 - td.w / 2;
	y = (float)h / 2 - td.h / 2;

	ge.getRenderHandler()->setRenderReference(this);
	ge.getRenderHandler()->setOffset(x, y);

	// Add Keybinds for player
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

void Player::unload()
{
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
	TransformData dt = getComponent<Transform>()->getTransformData();

	int windowWidth, windowHeight;
	ge.getWindowSize(&windowWidth, &windowHeight);

	if (keydowns.up) move(Up, deltaTime, dt);
	else if (keydowns.down) move(Down, deltaTime, dt);
	else if (keydowns.left) move(Left, deltaTime, dt);
	else if (keydowns.right) move(Right, deltaTime, dt);
}

void Player::render()
{
	Entity::render();
	GameEngine &ge = GameEngine::get();
	TransformData dt = getComponent<Transform>()->getTransformData();
	RenderHandler::RenderJob job;
	job.rect.x = dt.x;
	job.rect.y = dt.y;
	job.rect.w = dt.w;
	job.rect.h = dt.h;
	job.sprite = Color{ 255, 0, 0, 255 };
	job.parentLayer = getParentLayer();
	ge.getRenderHandler()->registerJob(job);
}