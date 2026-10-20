#pragma once
#include <SDL3/SDL_render.h>

#include <memory>
#include <vector>

#include "entity/component/component.hpp"
#include "layer/layer.hpp"

class Entity
{
   public:
	Entity() = default;
	virtual ~Entity() = default;
	virtual void load() = 0;
	virtual void unload() = 0;

	virtual inline void update(double deltaTime)
	{
		for (std::unique_ptr<Component> &c : m_components) c->update(deltaTime);
	}
	virtual inline void render()
	{
		for (std::unique_ptr<Component> &c : m_components) c->render();
	}

	inline void setParentLayer(Layer *layer) { m_parentLayer = layer; }
	inline Layer *getParentLayer() { return m_parentLayer; }

	inline void addComponent(std::unique_ptr<Component> component)
	{
		m_components.push_back(std::move(component));
	}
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

   private:
	Layer *m_parentLayer;
	std::vector<std::unique_ptr<Component>> m_components;
};