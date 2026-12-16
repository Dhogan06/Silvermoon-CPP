#include "handler/entity_handler.hpp"

#include <memory>
#include <variant>

#include "entity/entity.hpp"

EntityHandler::EntityHandler(Layer *parentLayer)
    : m_parentLayer(parentLayer)
{
}

void EntityHandler::load()
{
    for (const std::unique_ptr<Entity> &e : m_entities)
    {
        e->load();
    }
}
void EntityHandler::unload()
{
    for (const std::unique_ptr<Entity> &e : m_entities)
    {
        e->unload();
    }
}
void EntityHandler::update(double deltaTime)
{
    for (const std::unique_ptr<Entity> &e : m_entities)
    {
        e->update(deltaTime);
    }
    m_handleRequests();
}
void EntityHandler::render()
{
    for (const std::unique_ptr<Entity> &e : m_entities)
    {
        e->render();
    }
}

void EntityHandler::add(std::unique_ptr<Entity> entity)
{
    m_requests.emplace(
        Request{ EntityHandler::RequestType::Add,
                 std::variant<Entity *, std::unique_ptr<Entity>>(std::move(entity)) });
}
void EntityHandler::remove(Entity *entity)
{
    m_requests.emplace(
        Request{ EntityHandler::RequestType::Remove,
                 std::variant<Entity *, std::unique_ptr<Entity>>(entity) });
}

void EntityHandler::m_handleRequests()
{
    while (!m_requests.empty())
    {
        Request &req = m_requests.front();
        if (req.type == RequestType::Add)
        {
            const auto entity = std::get_if<std::unique_ptr<Entity>>(&req.entity);
            m_entities.push_back(std::move(*entity));
        }
        else if (req.type == RequestType::Remove)
        {
            const auto entity = std::get_if<Entity *>(&req.entity);
            std::erase_if(m_entities, [entity](const std::unique_ptr<Entity> &e)
            {
                return e.get() == *entity;
            });
        }
        m_requests.pop();
    }
}