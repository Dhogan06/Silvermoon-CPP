#pragma once

/**
 * @brief A struct with color data (r, g, b, a).
 * 
 */
struct Color
{
	int r;
	int g;
	int b;
	int a;

	Color() = default;
	Color(
		int r,
		int g,
		int b,
		int a)
		: r(r)
		, g(g)
		, b(b)
		, a(a)
	{
	}

	Color operator+(const Color &color)
	{
		return Color{ r + color.r, g + color.g, b + color.b, a + color.a };
	}

	Color operator-(const Color &color)
	{
		return Color{ r - color.r, g - color.g, b - color.b, a - color.a };
	}

	Color operator*(const Color &color)
	{
		return Color{ r * color.r, g * color.g, b * color.b, a * color.a };
	}

	Color operator/(const Color &color)
	{
		return Color{ r / color.r, g / color.g, b / color.b, a / color.a };
	}
};