#pragma once

#include <cstdint>

#include "util/types.hpp"

class Silvermoon
{
   public:
    static Silvermoon &get()
    {
        static Silvermoon instance;
        return instance;
    }

    Silvermoon(const Silvermoon &) = delete;
    Silvermoon operator=(const Silvermoon &) = delete;

    inline auto *getFonts()
    { return &m_fonts; }

   private:
    struct
    {
        AssetID pixelify12 = 0;
        AssetID pixelify24 = 0;
        AssetID pixelify48 = 0;
    } m_fonts;
    Silvermoon() = default;
};

uint8_t init();