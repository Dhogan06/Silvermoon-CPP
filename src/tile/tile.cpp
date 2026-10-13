#include <tile/tile.hpp>

void Tile::update(double deltaTime)
{
}

void Tile::render(SDL_Renderer *renderer)
{
    SDL_FRect rect{ .x = m_x, .y = m_y, .w = m_w, .h = m_h };
	SDL_SetRenderDrawColor(renderer, m_color.r, m_color.g, m_color.b, m_color.a);
	SDL_RenderFillRect(renderer, &rect);
}