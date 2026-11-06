#pragma once

#include <memory>
#include <unordered_map>

#include "util/texture.hpp"

class AssetHandler
{
   public:
    AssetHandler() = default;
    ~AssetHandler() = default;

    int addAsset(std::unique_ptr<Texture> texture);
    void deleteAsset(uint32_t id);
    Texture *const getAsset(uint32_t id);

   private:
    uint32_t m_counter = 0;
    std::unordered_map<uint32_t, std::unique_ptr<Texture>> m_textures;
};