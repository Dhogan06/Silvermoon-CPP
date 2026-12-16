#include "handler/asset_handler.hpp"

#include <format>

#include "util/log.hpp"
#include "util/types.hpp"

namespace
{
AssetID counter;
}

void AssetHandler::unload()
{ m_assets.clear(); }

AssetID AssetHandler::add(Asset asset)
{
    counter++;

    auto [it, inserted] = m_assets.emplace(counter, std::move(asset));
    if (!inserted)
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("Failed to add asset '{}' into map.", counter));
        return 0;
    }

    dauigi::log::Log(
        dauigi::log::LogType::Info,
        std::format("Asset added: id={} total={} \n", counter, m_assets.size()));

    return counter;
}

void AssetHandler::remove(AssetID id)
{
    dauigi::log::Log(dauigi::log::LogType::Info, std::format("Removing asset: id={}", id));
    m_assets.erase(id);
}

Asset *AssetHandler::get(AssetID id)
{
    auto it = m_assets.find(id);
    if (it == m_assets.end())
        return nullptr;
    return &it->second;
}