#pragma once

#include <string>
#include <utility>

struct SDL_Texture;
struct SDL_Renderer;

/**
 * @brief Owns an SDL_Texture and destroys it when it goes out of scope.
 *
 * Move-only. Must be destroyed or reset() BEFORE the SDL_Renderer is destroyed.
 */
struct Texture
{
	Texture() = default;
	explicit Texture(SDL_Texture *texture)
		: m_texture(texture)
	{
	}
	~Texture() { reset(); }

	Texture(const Texture &) = delete;
	Texture &operator=(const Texture &) = delete;

	Texture(Texture &&other) noexcept
		: m_texture(
			  std::exchange(
				  other.m_texture,
				  nullptr))
	{
	}
	Texture &operator=(Texture &&other) noexcept
	{
		if (this != &other)
		{
			reset();
			m_texture = std::exchange(other.m_texture, nullptr);
		}
		return *this;
	}

	// On failure you get an empty Texture, so check it (and SDL_GetError()).
	static Texture fromFile(
		SDL_Renderer *renderer,
		const std::string &path);
	static Texture createTarget(
		SDL_Renderer *renderer,
		int w,
		int h);

	// Destroys the current texture (if any) and optionally takes a new one.
	void reset(SDL_Texture *texture = nullptr);

	// Gives up ownership without destroying. You are now responsible for it.
	SDL_Texture *release() { return std::exchange(m_texture, nullptr); }

	// Non-owning access, for RenderJob, SDL_RenderTexture, etc.
	SDL_Texture *get() const { return m_texture; }

	explicit operator bool() const { return m_texture != nullptr; }

	bool getSize(
		float *w,
		float *h) const;

   private:
	SDL_Texture *m_texture = nullptr;
};