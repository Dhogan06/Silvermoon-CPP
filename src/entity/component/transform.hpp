#pragma once

#include "entity/component/component.hpp"

struct TransformData
{
    
	float &x;
	float &y;
	float &w;
	float &h;
    float &speed;
};

class Transform : public Component
{
   public:
	Transform(Entity *entity)
		: Component(entity) {}
	void load() override {}
	void unload() override {}
	void update(double deltaTime) override {}
	void render() override {}

	inline TransformData getTransformData() { return TransformData{ m_x, m_y, m_w, m_h, m_speed}; }

   private:
	float m_x = 0;
	float m_y = 0;
	float m_w = 32;
	float m_h = 32;
    float m_speed  = 100;
};