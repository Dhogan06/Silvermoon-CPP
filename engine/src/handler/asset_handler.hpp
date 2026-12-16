#pragma once

#include <unordered_map>
#include <vector>
#include <variant>

#include "util/types.hpp"

class AssetHandler
{
   public:
    AssetHandler() = default;
    ~AssetHandler() = default;

    AssetHandler(const AssetHandler &) = delete;
    AssetHandler &operator=(const AssetHandler &) = delete;
    AssetHandler(AssetHandler &&) = delete;
    AssetHandler &operator=(AssetHandler &&) = delete;

    void unload();

    AssetID add(Asset asset);
    void remove(AssetID id);
    Asset *get(AssetID id);

    template <typename T>
    T *getAs(AssetID id)
    {
        Asset *a = get(id);
        return a ? std::get_if<T>(a) : nullptr;
    }

   private:
    std::unordered_map<AssetID, Asset> m_assets;
};