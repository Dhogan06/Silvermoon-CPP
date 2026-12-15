#pragma once

#include <cstdint>
#include <memory>

#include "entity/entity.hpp"
#include "handler/entity_handler.hpp"
#include "util/identity.hpp"
#include "util/rect.hpp"
#include "util/vector2.hpp"

using LayerZIndex = uint8_t;

class Layer : public Identity
{
   public:
	explicit Layer(LayerZIndex zIndex)
		: m_zIndex(zIndex)
	{
	}
	explicit Layer(
		LayerZIndex zIndex,
		bool yOrdered)
		: m_zIndex(zIndex)
		, m_yOrdered(yOrdered)
	{
	}
	virtual ~Layer() = default;
	virtual void load();
	virtual void unload();
	virtual void update(double deltaTime);
	virtual void render();

	void addEntity(std::unique_ptr<Entity> entity);
	void removeEntity(Entity *entity);

	inline bool const isYOrdered() { return m_yOrdered; }

	inline LayerZIndex const getZIndex() { return m_zIndex; }
	
	inline Vector2 *const getRenderOffset() { return &m_renderOffset; }
	inline void setRenderOffset(Vector2 offset) { m_renderOffset = offset; }

	inline Rect *const getRenderBounds() { return &m_renderBounds; }
	inline void setRenderBounds(Rect bounds) { m_renderBounds = bounds; }
	
	inline Rect *const getRenderReference() { return m_renderReference; }
	inline void setRenderReference(Rect *reference) { m_renderReference = reference; }

	inline EntityHandler *getEntityHandler() { return &m_entityHandler; }

   private:
   	bool m_yOrdered = true;
	LayerZIndex m_zIndex = 0;
	Vector2 m_renderOffset = {0, 0};
	Rect m_renderBounds = {0, 0, 0, 0};
	Rect *m_renderReference = nullptr;
	EntityHandler m_entityHandler = EntityHandler(this);
};