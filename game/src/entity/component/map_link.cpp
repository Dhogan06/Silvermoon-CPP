#include "entity/component/map_link.hpp"

#include "entity/component/transform.hpp"
#include "layer/layer.hpp"
#include "handler/entity_handler.hpp"
#include "util/identity.hpp"
#include "util/names.hpp"

namespace
{
// void onCollisionWithPlayer(double deltaTime, Layer *parentLayer, std::string destination)
// {
//     GameEngine &ge = GameEngine::get();
//     LayerHandler *lh = ge.getLayerHandler();
//     timer += 1 * deltaTime;
//     std::cout << "Player Colliding with MapLink: " << m_timer << "\n";
//     if (timer > .5)
//     {
//         auto it = getFirstWithName(lh->begin(), lh->end(), destination);
//         if (it == lh->end())
//             return;
//         lh->disableLayer(parentLayer);
//         lh->enableLayer(it->get());
//         timer = 0;
//     }
// }
}  // namespace

MapLink::MapLink(Entity &entity, std::string destination)
    : Component(entity)
    , m_destination(std::move(destination))
{
}

void MapLink::load() {}
void MapLink::unload() {}
void MapLink::update(double deltaTime)
{
    EntityHandler *eh = getEntity().getParentLayer()->getEntityHandler();
    auto it = dauigi::identity::getFirstWithName(eh->begin(), eh->end(), PLAYER_N);
    if (it == eh->end())
        return;
    Entity *player = it->get();
    Transform *transform = getEntity().getComponent<Transform>();
    Transform *playerTransform = player->getComponent<Transform>();
    // if (transform->getRect().intersects(&playerTransform->getRect()))
        // onCollisionWithPlayer(deltaTime, getEntity().getParentLayer(), m_destination);
}
void MapLink::render() {}