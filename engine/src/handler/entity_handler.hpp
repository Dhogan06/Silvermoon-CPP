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
	Entity *getFirstWithName(std::string name);
	Entity *getFirstWithType(std::string type);
	std::vector<Entity *> getAllWithType(std::string type);
	Entity *getFirstWithTag(std::string tag);
	std::vector<Entity *> getAllWithTag(std::string tag);

   private:
	std::vector<std::unique_ptr<Entity>> m_entities;
};