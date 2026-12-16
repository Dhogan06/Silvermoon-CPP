#include "entity/component/player_input.hpp"

#include "entity/component/transform.hpp"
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

namespace
{
void move(
	double deltaTime,
	Direction direction,
	Rect *rect,
	Vector2 *speed)
{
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

void loadKeybinds(GameEngine &gameEngine)
{
    KeybindHandler *kbh = gameEngine.getKeybindHandler();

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
}  // namespace

PlayerInput::PlayerInput(Entity &entity)
    : Component(entity)
{
}

void PlayerInput::load() 
{
	GameEngine &ge = GameEngine::get();

	// Set player as rendering referance for scrolling world (Camera).
	float x, y; 
	int w, h;
	ge.getWindowSize(&w, &h);
	Rect &rect = getEntity().getComponent<Transform>()->getRect();

	x = (float)w / 2 - rect.w / 2;
	y = (float)h / 2 - rect.h / 2;

	getEntity().getParentLayer()->setRenderReference(&rect);
	getEntity().getParentLayer()->setRenderOffset({x, y});
	loadKeybinds(ge);
}
void PlayerInput::unload() 
{
    GameEngine &ge = GameEngine::get();
	// NOTE: SDLK is okay for now, no reason to make a struct for keys.
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_W));
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_S));
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_A));
	ge.getKeybindHandler()->removeKeybind(ge.getKeybindHandler()->getKeybind(SDLK_D));
}
void PlayerInput::update(double deltaTime) 
{
	GameEngine &ge = GameEngine::get();
	Transform *transform = getEntity().getComponent<Transform>();
	Rect &rect = transform->getRect();
    Vector2 speed{200, 200};
	int windowWidth, windowHeight;
	ge.getWindowSize(&windowWidth, &windowHeight);

	if (keydowns.up) move(deltaTime, Up, &rect, &speed);
	else if (keydowns.down) move(deltaTime, Down, &rect, &speed);
	else if (keydowns.left) move(deltaTime, Left, &rect, &speed);
	else if (keydowns.right) move(deltaTime, Right, &rect, &speed);
}
void PlayerInput::render() {}