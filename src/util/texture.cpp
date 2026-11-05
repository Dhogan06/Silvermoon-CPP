#include "texture.hpp"

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>

Texture Texture::fromFile(
	SDL_Renderer *renderer,
	const std::string &path)
{
	return Texture(IMG_LoadTexture(renderer, path.c_str()));
}

Texture Texture::createTarget(
	SDL_Renderer *renderer,
	int w,
	int h)
{
	return Texture(SDL_CreateTexture(
		renderer,
		SDL_PIXELFORMAT_RGBA32,
		SDL_TEXTUREACCESS_TARGET,
		w,
		h));
}

void Texture::reset(SDL_Texture *texture)
{
	if (m_texture) SDL_DestroyTexture(m_texture);
	m_texture = texture;
}

bool Texture::getSize(
	float *w,
	float *h) const
{
	return m_texture && SDL_GetTextureSize(m_texture, w, h);
}