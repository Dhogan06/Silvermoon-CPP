#include "util/font.hpp"
#include <iostream>
#include "SDL3_ttf/SDL_ttf.h"

Font Font::fromFile(const std::string &path, float size)
{
    TTF_Font *font = TTF_OpenFont(path.c_str(), size);
    if (!font)
    {
        std::cerr << "Failed to load font '" << path << "': "
                  << SDL_GetError() << std::endl;
    }
    return Font(font);
}

void Font::reset(TTF_Font *font)
{
    if (m_font) TTF_CloseFont(m_font);
    font = m_font;
}