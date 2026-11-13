#pragma once

#include "entity/entity.hpp"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

class MapObject : public Entity
{
   public:
	MapObject(json properties);
	~MapObject() = default;

	void load() override;
	void unload() override;
	void update(double deltaTime) override;
	void render() override;

	inline json *getProperties() { return &m_properties; }

   private:
	json m_properties = json::object();
};