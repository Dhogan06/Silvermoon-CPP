#pragma once

#include <memory>
#include <vector>

#include "entity/component/component.hpp"

class Layer;
/**
 * @brief The entity class, it makes up most objects.
 * 
 */
class Entity
{
   public:
	Entity(std::string name) : m_name(name) {};
	virtual ~Entity() = default;
	virtual void load() = 0;
	virtual void unload() = 0;

	virtual void update(double deltaTime);
	virtual void render();

	inline Layer *getParentLayer() { return m_parentLayer; }
	inline void setParentLayer(Layer *layer) { m_parentLayer = layer; }

	void addComponent(std::unique_ptr<Component> component);
	template <typename T>
	inline T *getComponent()
	{
		for (std::unique_ptr<Component> &c : m_components)
		{
			T *casted = dynamic_cast<T *>(c.get());
			if (casted) return casted;
		}
		return nullptr;
	}

	inline std::uint32_t getID() { return m_ID; }
	inline void setID(std::uint32_t ID) { m_ID = ID; }
	inline std::string getName() { return m_name; }

   private:
	std::uint32_t m_ID = 0;
	std::string m_name = NULL;
	Layer *m_parentLayer = nullptr;
	std::vector<std::unique_ptr<Component>> m_components;
};