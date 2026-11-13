#include "entity/map_object.hpp"

#include <memory>

#include "entity/component/transform.hpp"
#include "entity/entity.hpp"

MapObject::MapObject(json properties)
	: Entity("MapObject")
	, m_properties(properties)
{
	addComponent(std::make_unique<Transform>(this));
}

void MapObject::load() {}
void MapObject::unload() {}
void MapObject::update(double deltaTime) {}
void MapObject::render() {}