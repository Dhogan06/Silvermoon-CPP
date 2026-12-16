#pragma once

#include <concepts>
#include <memory>
#include <utility>
#include <vector>

// #include "entity/component/component.hpp"
#include "util/identity.hpp"

class Component;
class Layer;

/// The entity class. Almost every object in the game will be an entity.
class Entity final : public dauigi::identity::Identity
{
   public:
    Entity(Layer &parentLayer);
    ~Entity();

    void load();
    void unload() noexcept;
    void update(double deltaTime);
    void render();

    inline Layer *getParentLayer()
    {
        return &m_parentLayer;
    }

    template <std::derived_from<Component> T, typename... Args>
    T &addComponent(Args &&...args)
    {
        if (T *existing = getComponent<T>())
            return *existing;

        auto component = std::make_unique<T>(*this, std::forward<Args>(args)...);
        T &ref = *component;
        m_components.push_back(std::move(component));
        if (m_loaded)
            ref.load();
        return ref;
    }

    template <std::derived_from<Component> T>
    T *getComponent()
    {
        for (const std::unique_ptr<Component> &c : m_components)
        {
            T *casted = dynamic_cast<T *>(c.get());
            if (casted)
                return casted;
        }
        return nullptr;
    }

   private:
    bool m_loaded = false;
    Layer &m_parentLayer;
    std::vector<std::unique_ptr<Component>> m_components;
};