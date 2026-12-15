#include "layer/layer.hpp"

#include <memory>

#include "entity/entity.hpp"

void Layer::load()
{
    m_entityHandler.load();
}
void Layer::unload()
{
    m_entityHandler.unload();
}
void Layer::update(double deltaTime)
{
    m_entityHandler.update(deltaTime);
}
void Layer::render()
{
    m_entityHandler.render();
}

void Layer::addEntity(std::unique_ptr<Entity> entity)
{
    if (!entity)
        return;
    entity->load();
    m_entityHandler.add(std::move(entity));
}

void Layer::removeEntity(Entity *entity)
{
    if (!entity)
        return;
    entity->unload();
    m_entityHandler.remove(entity);
}