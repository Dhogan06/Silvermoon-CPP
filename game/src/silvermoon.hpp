#pragma once

#include <cstdint>
#include <memory>

#include "entity/entity.hpp"
#include "util/types.hpp"

// namespace
// {
struct Fonts
{
    AssetID pixelify12 = 0;
    AssetID pixelify24 = 0;
    AssetID pixelify48 = 0;
};

struct Music
{
    AssetID id1 = 0;
    AssetID id2 = 0;
};

// }  // namespace

inline Fonts fonts;
inline Music music;

uint8_t init();
std::unique_ptr<Entity> createPlayer(Layer &parentLayer);