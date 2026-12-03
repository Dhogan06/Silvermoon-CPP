#pragma once

#include <memory>
#include <vector>

#include "entity/entity.hpp"

class EntityHandler
{
   public:
	void load();
	void unload();
	void update(double deltaTime);
	void render();

	void add(std::unique_ptr<Entity> entity);
	void remove(Entity *);

	Entity *get(uint32_t index);

	inline auto begin() { return m_entities.begin(); }
	inline auto end() { return m_entities.end(); }

   private:
	std::vector<std::unique_ptr<Entity>> m_entities;
};