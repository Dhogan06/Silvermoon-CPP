#include "util/font.hpp"

#include <SDL3_ttf/SDL_ttf.h>

#include <format>

#include "SDL3/SDL_error.h"
#include "util/log.hpp"

Font Font::fromFile(const std::string &path, float size)
{
    TTF_Font *font = TTF_OpenFont(path.c_str(), size);
    if (!font)
    {
        dauigi::log::Log(
            dauigi::log::LogType::Error,
            std::format("Failed to load font '{}':\n	{}", path, SDL_GetError()));
    }
    return Font(font);
}

void Font::reset(TTF_Font *font)
{
    if (m_font)
        TTF_CloseFont(m_font);
    m_font = font;
}