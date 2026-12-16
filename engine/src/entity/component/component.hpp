#pragma once

class Entity;

class Component
{
   public:
	Component(Entity &entity)
		: m_entity(entity)
	{
	}
	virtual ~Component() = default;

	virtual void load() = 0;
	virtual void unload() = 0;
	virtual void update(double deltaTime) = 0;
	virtual void render() = 0;

	Entity &getEntity() { return m_entity; }

   private:
	bool m_loaded = false;
	Entity &m_entity;
};