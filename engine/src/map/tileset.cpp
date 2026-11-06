#include "map/tileset.hpp"

#include <fstream>
#include <nlohmann/detail/macro_scope.hpp>
#include <nlohmann/json.hpp>

#include "game_engine.hpp"
#include "util/texture.hpp"

using json = nlohmann::json;

Tileset::Tileset(
	std::string path,
	int firstgid)
	: m_path(path)
	, m_firstgid(firstgid)
{
	std::ifstream ifstream(m_path);
	m_tilesetData = json::parse(ifstream).get<mapdata::TilesetData>();
}

void Tileset::load()
{
	GameEngine &ge = GameEngine::get();

	m_tilesetID = ge.getAssetHandler()->addAsset(
		std::make_unique<Texture>(Texture::fromFile(ge.getRenderer(), m_tilesetData.image)));
}

void Tileset::unload()
{
	GameEngine &ge = GameEngine::get();
	ge.getAssetHandler()->deleteAsset(m_tilesetID);
}