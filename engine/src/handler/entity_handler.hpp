#pragma once

#include <memory>
#include <queue>
#include <variant>
#include <vector>

#include "entity/entity.hpp"

// class EntityHandler
// {
//    public:
// 	void load();
// 	void unload();
// 	void update(double deltaTime);
// 	void render();

// 	void add(std::unique_ptr<Entity> entity);
// 	void remove(Entity *);

// 	Entity *get(uint32_t index);

// 	inline auto begin() { return m_entities.begin(); }
// 	inline auto end() { return m_entities.end(); }

//    private:
// 	std::vector<std::unique_ptr<Entity>> m_entities;
// };

/// Handles entities, can be more then one handler a project.
class EntityHandler
{
   public:
   public:
    /// @param parentLayer The handlers parent layer.
    EntityHandler(Layer *parentLayer);
    ~EntityHandler() = default;

    void load();
    void unload();
    /// @param deltaTime The time between each frame.
    void update(double deltaTime);
    void render();

    void add(std::unique_ptr<Entity> entity);
    void remove(Entity *entity);

    inline auto begin() { return m_entities.begin(); }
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