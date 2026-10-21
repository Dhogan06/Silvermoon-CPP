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