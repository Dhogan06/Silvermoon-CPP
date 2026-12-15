#include "entity/map_link.hpp"

#include <iostream>
#include <memory>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "game_engine.hpp"
#include "handler/entity_handler.hpp"
#include "handler/layer_handler.hpp"
#include "util/identity.hpp"
#include "util/names.hpp"

namespace
{
float timer = 0;

void onCollisionWithPlayer(double deltaTime, Layer *parentLayer, std::string destination)
{
    GameEngine &ge = GameEngine::get();
    LayerHandler *lh = ge.getLayerHandler();
    timer += 1 * deltaTime;
    std::cout << "Player Colliding with MapLink: " << timer << "\n";
    if (timer > .5)
    {
        auto it = getFirstWithName(lh->begin(), lh->end(), destination);
        if (it == lh->end())
            return;
        lh->disableLayer(parentLayer);
        lh->enableLayer(it->get());
        timer = 0;
    }
}
}  // namespace

MapLink::MapLink(std::string destination)
    : Entity("none")
{
    type = MAP_LINK_TY;
    addComponent(std::make_unique<Transform>(this));
    m_destination = destination;
    std::cout << "Created Map Link! \n";
}

void MapLink::load() {}

void MapLink::unload() {}

void MapLink::update(double deltaTime)
{
    // GameEngine &ge = GameEngine::get();
    EntityHandler *eh = getParentLayer()->getEntityHandler();
    auto it = getFirstWithName(eh->begin(), eh->end(), PLAYER_N);
    if (it == eh->end())
        return;
    Entity *player = it->get();
    Transform *transform = getComponent<Transform>();
    Transform *playerTransform = player->getComponent<Transform>();
    if (transform->getRect()->intersects(playerTransform->getRect()))
        onCollisionWithPlayer(deltaTime, getParentLayer(), m_destination);
}

void MapLink::render() {}