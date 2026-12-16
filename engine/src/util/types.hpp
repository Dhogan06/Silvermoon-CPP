#pragma once

#include <cstdint>
#include <variant>
#include "util/audio.hpp"
#include "util/color.hpp"
#include "util/font.hpp"
#include "util/texture.hpp"

using LayerZIndex = uint8_t;

using AssetID = std::size_t;
using Asset = std::variant<Texture, Font, Audio>;

using Sprite = std::variant<Color, AssetID>;
