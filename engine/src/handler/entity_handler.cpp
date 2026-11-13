#include "handler/entity_handler.hpp"

#include <algorithm>
#include <memory>
#include <vector>

#include "entity/entity.hpp"

uint32_t id_counter = 0;

// EntityHandler
void EntityHandler::load()
{
	for (std::unique_ptr<Entity> &e : m_entities) e->load();
}

void EntityHandler::unload()
{
	for (std::unique_ptr<Entity> &e : m_entities) e->unload();
}

void EntityHandler::update(double deltaTime)
{
	for (std::unique_ptr<Entity> &e : m_entities) e->update(deltaTime);
}

void EntityHandler::render()
{
	for (std::unique_ptr<Entity> &e : m_entities) e->render();
}

void EntityHandler::add(std::unique_ptr<Entity> entity)
{
	id_counter++;
	entity->getIdentity()->ID = id_counter;
	entity->load();
	m_entities.push_back(std::move(entity));
}

void EntityHandler::remove(Entity *entity)
{
	entity->unload();
	std::erase_if(
		m_entities,
		[entity](const std::unique_ptr<Entity> &e) { return entity == e.get(); });
}

Entity *EntityHandler::get(uint32_t index)
{
	return m_entities.at(index).get();
}
Entity *EntityHandler::getFirstWithName(std::string name)
{
	auto it = std::find_if(
		m_entities.begin(),
		m_entities.end(),
		[name](const std::unique_ptr<Entity> &entity)
		{
			if (entity->getIdentity()->name == name) return true;
			return false;
		});

	if (it == m_entities.end()) return nullptr;

	return it->get();
}
Entity *EntityHandler::getFirstWithType(std::string type)
{
	auto it = std::find_if(
		m_entities.begin(),
		m_entities.end(),
		[type](const std::unique_ptr<Entity> &entity)
		{
			if (entity->getIdentity()->type == type) return true;
			return false;
		});

	if (it == m_entities.end()) return nullptr;

	return it->get();
}
std::vector<Entity *> EntityHandler::getAllWithType(std::string type)
{
	std::vector<Entity *> result;
	for (std::unique_ptr<Entity> &entity : m_entities)
		if (entity->getIdentity()->type == type) result.push_back(entity.get());
	return result;
}
Entity *EntityHandler::getFirstWithTag(std::string tag)
{
	auto it = std::find_if(
		m_entities.begin(),
		m_entities.end(),
		[tag](const std::unique_ptr<Entity> &entity)
		{
			for (std::string etag : entity->getIdentity()->tags)
				if (etag == tag) return true;
			return false;
		});

	if (it == m_entities.end()) return nullptr;

	return it->get();
}
std::vector<Entity *> EntityHandler::getAllWithTag(std::string tag)
{
	std::vector<Entity *> result;
	for (std::unique_ptr<Entity> &entity : m_entities)
		for (std::string etag : entity->getIdentity()->tags)
		{
			if (etag == tag)
			{
				result.push_back(entity.get());
				break;
			}
		}
	return result;
}
