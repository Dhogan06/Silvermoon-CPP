#pragma once

/**
 * @brief A struct with data for a rect used for bounds, entity transform, etc.
 *
 */
struct Rect
{
	float x;
	float y;
	float w;
	float h;

	Rect() = default;
	Rect(
		float x,
		float y,
		float w,
		float h)
		: x(x)
		, y(y)
		, w(w)
		, h(h)
	{
	}

	inline bool intersects(const Rect *rect)
	{
		if (((x > rect->x && x < rect->x + rect->w) || (x < rect->x && x + w > rect->x)) &&
			((y > rect->y && y < rect->y + rect->h) || (y < rect->y && y + h > rect->y)))
			return true;
		return false;
	}

	Rect operator+(const Rect &rect)
	{
		return Rect{ x + rect.x, y + rect.y, w + rect.w, h + rect.h };
	}

	Rect operator-(const Rect &rect)
	{
		return Rect{ x - rect.x, y - rect.y, w - rect.w, h - rect.h };
	}

	Rect operator*(const Rect &rect)
	{
		return Rect{ x * rect.x, y * rect.y, w * rect.w, h * rect.h };
	}

	Rect operator/(const Rect &rect)
	{
		return Rect{ x / rect.x, y / rect.y, w / rect.w, h / rect.h };
	}
};
