#pragma once

class Entity;
/**
 * @brief A abstract class used for adding data and functions to an entity.
 * 
 */
class Component
{
   public:
	Component(Entity *entity)
		: m_parentEntity(entity)
	{
	}
	virtual ~Component() = default;
	virtual void load() = 0;
	virtual void unload() = 0;
	virtual void update(double deltaTime) = 0;
	virtual void render() = 0;

	Entity *getParentEntity() { return m_parentEntity; }

   private:
	Entity *m_parentEntity;
};