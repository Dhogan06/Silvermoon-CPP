#include "handler/asset_handler.hpp"

#include <iostream>

#include "util/types.hpp"

void AssetHandler::unload()
{
	m_assets.clear();
}

AssetID AssetHandler::add(Asset asset)
{
	m_counter++;

	auto [it, inserted] = m_assets.emplace(m_counter, std::move(asset));
	if (!inserted)
	{
		std::cerr << "Error: Asset ID " << m_counter << " already exists!" << std::endl;
		return 0;
	}

	std::cout << "Asset added: id=" << m_counter << " total=" << m_assets.size() << std::endl;

	return m_counter;
}

void AssetHandler::remove(AssetID id)
{
	std::cout << "Removing asset: " << id << std::endl;
	m_assets.erase(id);
}

Asset *AssetHandler::get(AssetID id)
{
	auto it = m_assets.find(id);
	if (it == m_assets.end()) return nullptr;
	return &it->second;
}