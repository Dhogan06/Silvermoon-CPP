#include "entity/entity.hpp"

#include <cstddef>
#include <memory>

#include "entity/component/component.hpp"

Entity::Entity(Layer &parentLayer)
    : m_parentLayer(parentLayer)
{
}
Entity::~Entity()
{
    unload();
}

void Entity::load()
{
    if (m_loaded)
        return;
    m_loaded = true;
    for (std::size_t i = 0; i < m_components.size(); ++i)
        m_components[i]->load();
}
void Entity::unload() noexcept
{
    if (!m_loaded)
        return;
    for (std::size_t i = 0; i < m_components.size(); ++i)
        m_components[i]->unload();
    m_loaded = false;
}

void Entity::update(double deltaTime)
{
    for (std::size_t i = 0; i < m_components.size(); ++i)
        m_components[i]->update(deltaTime);
}

void Entity::render()
{
    for (std::size_t i = 0; i < m_components.size(); ++i)
        m_components[i]->render();
}