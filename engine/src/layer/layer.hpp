#pragma once

#include <cstdint>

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
	virtual void load() = 0;
	virtual void unload() = 0;
	virtual void update(double deltaTime) = 0;
	virtual void render() = 0;

	inline LayerZIndex const getZIndex() { return m_zIndex; }

	inline Rect *const getRenderBounds() { return &m_renderBounds; }
	inline void setRenderBounds(Rect bounds) { m_renderBounds = bounds; }
	
	inline Rect *const getRenderReference() { return m_renderReference; }
	inline void setRenderReference(Rect *reference) { m_renderReference = reference; }

	inline Vector2 *const getRenderOffset() { return &m_renderOffset; }
	inline void setRenderOffset(Vector2 offset) { m_renderOffset = offset; }
	
	inline bool const isYOrdered() { return m_yOrdered; }

   private:
	LayerZIndex m_zIndex = 0;
	Rect m_renderBounds;
	Rect *m_renderReference;
	Vector2 m_renderOffset;
	bool m_yOrdered = true;
};