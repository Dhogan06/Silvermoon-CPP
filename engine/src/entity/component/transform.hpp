#pragma once

#include "entity/component/component.hpp"
#include "util/rect.hpp"
#include "util/vector2.hpp"

/**
 * @brief A component for an entity that contains the position and size.
 * 
 */
class Transform : public Component
{
   public:
	Transform(Entity *entity)
		: Component(entity)
	{
	}
	void load() override {}
	void unload() override {}
	void update(double deltaTime) override {}
	void render() override {}

	inline Rect *getRect() { return &m_rect; }
	inline void setRect(Rect rect) { m_rect = rect; }

	inline Vector2 *getSpeed() { return &m_speed; }
	inline void setSpeed(Vector2 speed) { m_speed = speed; }

   private:
	Rect m_rect{ 0, 0, 0, 0 };
	Vector2 m_speed{ 0, 0 };
};