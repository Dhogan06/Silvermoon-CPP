#pragma once

#include <cstdint>
#include <string>

class Layer
{
   public:
	Layer(
		std::string name,
		std::uint8_t zIndex,
		bool orderByY = true,
		bool renderOnScreen = false)
		: m_name(name)
		, m_zIndex(zIndex)
		, m_orderByY(orderByY)
		, m_renderOnScreen(renderOnScreen)
	{
	}
	virtual ~Layer() = default;
	virtual void load() = 0;
	virtual void unload() = 0;
	virtual void update(double deltaTime) = 0;
	virtual void render() = 0;

	inline std::uint32_t getID() { return m_ID; }
	inline void setID(std::uint32_t ID) { m_ID = ID; }

	inline std::string const getName() { return m_name; }
	inline std::uint8_t const getZIndex() { return m_zIndex; }

	inline bool const isOrderByY() { return m_orderByY; }
	inline bool const isRenderOnScreen() { return m_renderOnScreen; }

   private:
	std::uint32_t m_ID;
	std::string m_name;
	std::uint8_t m_zIndex;
	bool m_orderByY;
	bool m_renderOnScreen;
};