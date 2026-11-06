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
	Entity *const get(uint32_t index);
	Entity *const get(std::string name);

   private:
	std::vector<std::unique_ptr<Entity>> m_entities;
};