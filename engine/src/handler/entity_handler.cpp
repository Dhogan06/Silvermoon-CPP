#include "handler/entity_handler.hpp"

#include <algorithm>
#include <vector>
#include <memory>

#include "entity/entity.hpp"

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
	entity->setID(m_entities.size());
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

Entity *const EntityHandler::get(uint32_t index) { return m_entities.at(index).get(); }
Entity *const EntityHandler::get(std::string name) 
{
	auto it = std::find_if(m_entities.begin(), m_entities.end(), [name](const std::unique_ptr<Entity>& entity)
	{
		return entity->getName() == name;
	});
	return it->get();
}