#pragma once

#include <memory>
#include <queue>
#include <variant>
#include <vector>

#include "entity/entity.hpp"

/// Handles entities. Multiple can be made and put anywhere as long as there is a parent layer.
class EntityHandler
{
   public:
    /// @param parentLayer The handlers parent layer.
    EntityHandler(Layer *parentLayer);
    ~EntityHandler() = default;

    EntityHandler(const EntityHandler &) = delete;
    EntityHandler &operator=(const EntityHandler &) = delete;
    EntityHandler(EntityHandler &&) = delete;
    EntityHandler &operator=(EntityHandler &&) = delete;

    /// Loads the handler. Probably dont ever have to use this.
    void load();

    /// Unloads the handler. Proabably dont ever have to use this.
    void unload();

    /// Updates all entities.
    ///
    /// @param deltaTime The time between each frame.
    void update(double deltaTime);

    /// Renders all entities.
    void render();

    /// Adds and entity to the vector.
    ///
    /// @param entity The entity to add.
    void add(std::unique_ptr<Entity> entity);

    /// Removes an entity from the vector.
    ///
    /// @param entity A pointer to the entity.
    void remove(Entity *entity);

    /// Get the begin iterator to the entities vector.
    ///
    /// @returns Iterator to begin of entities vector. 
    inline auto begin() { return m_entities.begin(); }

    /// Get the end iterator to the entities vector.
    ///
    /// @returns Iterator to end of entities vector.
    inline auto end() { return m_entities.end(); }

   private:
    void m_handleRequests();
   private:
    enum class RequestType
    {
        Add,
        Remove,
    };
    struct Request
    {
        RequestType type;
        std::variant<Entity *, std::unique_ptr<Entity>> entity;
    };

	Layer *m_parentLayer = nullptr;
    std::vector<std::unique_ptr<Entity>> m_entities;
    std::queue<Request> m_requests;
};