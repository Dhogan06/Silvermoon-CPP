#include "entity/component/render.hpp"

#include "entity/component/component.hpp"
#include "entity/component/transform.hpp"
#include "entity/entity.hpp"
#include "game_engine.hpp"
#include "handler/render_handler.hpp"
#include "util/types.hpp"

Render::Render(Entity &entity)
    : Component(entity)
{
}

Render::Render(Entity &entity, Sprite sprite)
    : Component(entity)
    , m_sprite(sprite)
{
}

void Render::load() {}
void Render::unload() {}
void Render::update(double deltaTime) {}
void Render::render()
{
    Transform *transform = getEntity().getComponent<Transform>();
    RenderHandler::RenderJob job{ transform->getRect(), m_sprite, getEntity().getParentLayer() };
    GameEngine::get().getRenderHandler()->registerJob(job);
}
