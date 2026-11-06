#include "handler/asset_handler.hpp"

#include <memory>

#include "util/texture.hpp"

int AssetHandler::addAsset(std::unique_ptr<Texture> texture)
{
    m_counter++;
	m_textures.emplace(m_counter, std::move(texture));
	return m_counter;
}

void AssetHandler::deleteAsset(uint32_t id)
{
	m_textures.erase(id);
}

Texture *const AssetHandler::getAsset(uint32_t id)
{
	return m_textures.at(id).get();
}