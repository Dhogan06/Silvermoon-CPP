#include "layer/tutorial_0.hpp"

#include <memory>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "game_engine.hpp"
#include "handler/asset_handler.hpp"
#include "handler/entity_handler.hpp"
#include "handler/layer_handler.hpp"
#include "layer/layer.hpp"
#include "silvermoon.hpp"
#include "util/identity.hpp"
#include "util/names.hpp"
#include "util/texture.hpp"
#include "util/vector2.hpp"

namespace
{
Vector2 getPlayerSpawn(Layer *layer)
{
    Vector2 vec2;
    GameEngine &ge = GameEngine::get();
    EntityHandler *entityHandler = layer->getEntityHandler();
    auto it = dauigi::identity::getFirstWithName(
        entityHandler->begin(), entityHandler->end(), PLAYER_SPAWN_N);
    if (it == entityHandler->end())
        return { 0, 0 };
    Entity *mapObj = it->get();
    Transform *mapTransform = mapObj->getComponent<Transform>();
    vec2.x = mapTransform->getRect().x;
    vec2.y = mapTransform->getRect().y;
    return vec2;
}

}  // namespace

void Tutorial_0::load()
{
    Layer::load();
    GameEngine &ge = GameEngine::get();
    AssetHandler *assetHandler = ge.getAssetHandler();
    LayerHandler *layerHandler = ge.getLayerHandler();

    m_map.load();

    float w, h;
    assetHandler->getAs<Texture>(m_map.getMapTextureID())->getSize(&w, &h);
    setRenderBounds({ 0, 0, w, h });

    std::unique_ptr<Entity> player = std::move(createPlayer(*this));
    player->load();
    addEntity(std::move(player));
}

void Tutorial_0::unload()
{
    Layer::unload();
    m_map.unload();
}

void Tutorial_0::update(double deltaTime)
{ Layer::update(deltaTime); }

void Tutorial_0::render()
{
    Layer::render();
    m_map.render();
}