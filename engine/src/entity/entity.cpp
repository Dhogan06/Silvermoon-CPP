#include "entity/entity.hpp"

#include <algorithm>

#include "entity/component/component.hpp"

void Entity::load() {}
void Entity::unload() {}

void Entity::update(double deltaTime)
{
    for (std::unique_ptr<Component> &c : m_components)
        c->update(deltaTime);
}

void Entity::render()
{
    for (std::unique_ptr<Component> &c : m_components)
        c->render();
}

void Entity::addComponent(std::unique_ptr<Component> component)
{
    if (std::any_of(
            m_components.begin(), m_components.end(),
            [&component](const std::unique_ptr<Component> &c) { return c == component; }))
    {
        // TODO: Handle when component does exist.
        return;
    }
    component->load();
    m_components.push_back(std::move(component));
}
