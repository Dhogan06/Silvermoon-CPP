#include "entity/component/transform.hpp"
#include "entity/component/component.hpp"

Transform::Transform(Entity &entity)
    : Component(entity)
{
}

Transform::Transform(Entity &entity, const Rect &rect)
    : Component(entity)
    , m_rect(rect)
{
}

void Transform::load() {}
void Transform::unload() {}
void Transform::update(double deltaTime) {}
void Transform::render() {}