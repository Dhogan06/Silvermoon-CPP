#pragma once

#include <utility>
#include <string>

struct TTF_Font;

struct Font
{
	Font() = default;
	explicit Font(TTF_Font *font)
		: m_font(font)
	{
	}
	~Font() { reset(); }

	Font(const Font &) = delete;
	Font &operator=(const Font &) = delete;

	Font(Font &&other) noexcept
		: m_font(
			  std::exchange(
				  other.m_font,
				  nullptr))
	{
	}
    const Font &operator=(Font &&other) noexcept
    {
        if (this != &other)
        {
            reset();
            m_font = std::exchange(other.m_font, nullptr);
        }
        return *this;
    }

    static Font fromFile(const std::string &path, float size);

	void reset(TTF_Font *font = nullptr);
	TTF_Font *release() { return std::exchange(m_font, nullptr); }
	TTF_Font *get() const { return m_font; }

    explicit operator bool() const { return m_font != nullptr; }

   private:
	TTF_Font *m_font = nullptr;
};