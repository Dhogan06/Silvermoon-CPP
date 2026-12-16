#pragma once

#include "entity/component/component.hpp"
#include "util/rect.hpp"

class Transform final : public Component
{
   public:
	Transform(Entity &entity);
	explicit Transform(Entity &entity, const Rect &rect);
	~Transform() = default;

	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;

	inline Rect &getRect() { return m_rect; }

   private:
	Rect m_rect{ 0, 0, 0, 0 };
};