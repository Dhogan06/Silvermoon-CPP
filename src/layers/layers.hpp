#pragma once

#include <cstdint>
#include <memory>
#include <string>

class Layer
{
   public:
	Layer(std::string name, std::uint8_t zIndex) : m_name(name), m_zIndex(zIndex) {}
	virtual ~Layer() = default;
	virtual void load() = 0;
	virtual void unload() = 0;
	virtual void update(double deltaTime) = 0;
	virtual void render() = 0;
	std::unique_ptr<Layer> replace(std::unique_ptr<Layer> layer);
	inline std::string const getName()
	{
		return m_name;
	}
	inline std::uint8_t const getZIndex()
	{
		return m_zIndex;
	}

   private:
	std::string m_name;
	std::uint8_t m_zIndex;
};

void sortLayers();