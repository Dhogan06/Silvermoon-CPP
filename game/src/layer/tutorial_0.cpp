#include "layer/tutorial_0.hpp"

#include <memory>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "entity/player.hpp"
#include "game_engine.hpp"
#include "handler/asset_handler.hpp"
#include "handler/entity_handler.hpp"
#include "handler/layer_handler.hpp"
#include "layer/layer.hpp"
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
    auto it = getFirstWithName(entityHandler->begin(), entityHandler->end(), PLAYER_SPAWN_N);
    if (it == entityHandler->end())
        return { 0, 0 };
    Entity *mapObj = it->get();
    Transform *mapTransform = mapObj->getComponent<Transform>();
    vec2.x = mapTransform->getRect()->x;
    vec2.y = mapTransform->getRect()->y;
    return vec2;
}

void spawnPlayer(Layer *parentLayer)
{
    GameEngine &ge = GameEngine::get();

    std::unique_ptr<Player> player = std::make_unique<Player>();
    Transform *playerTransform = player->getComponent<Transform>();
    Rect *rect = playerTransform->getRect();

    Vector2 playerSpawn = getPlayerSpawn(parentLayer);
    Rect newRect{ playerSpawn.x, playerSpawn.y, rect->w, rect->h };

    playerTransform->setRect(newRect);
    player->setParentLayer(parentLayer);
    player->name = PLAYER_N;

    parentLayer->addEntity(std::move(player));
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
    spawnPlayer(this);
    layerHandler->enableLayer(
        getFirstWithName(layerHandler->begin(), layerHandler->end(), HUD_N)->get());
}

void Tutorial_0::unload()
{
    Layer::unload();
    GameEngine &ge = GameEngine::get();
    LayerHandler *layerHandler = ge.getLayerHandler();

    auto it = getFirstWithName(layerHandler->begin(), layerHandler->end(), HUD_N);
    if (it != layerHandler->end())
    {
        ge.getLayerHandler()->disableLayer(it->get());
    }
    m_map.unload();
}

void Tutorial_0::update(double deltaTime)
{ Layer::update(deltaTime); }

void Tutorial_0::render()
{
    Layer::render();
    m_map.render();
}