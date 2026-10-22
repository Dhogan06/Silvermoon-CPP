#pragma once

/**
 * @brief A struct that contains x, y for using in positions, speed, distance and other data in a 2D space.
 * 
 * 
 */
struct Vector2
{
	float x = 0;
	float y = 0;

    Vector2() = default;

    Vector2(float x, float y) : x(x), y(y) {};

	Vector2 operator+(const Vector2 &vector2)
	{
		return Vector2{ this->x + vector2.x, this->y + vector2.y };
	}

	Vector2 operator-(const Vector2 &vector2)
	{
		return Vector2{ this->x - vector2.x, this->y - vector2.y };
	}

	Vector2 operator*(const Vector2 &vector2)
	{
		return Vector2{ this->x * vector2.x, this->y * vector2.y };
	}

	Vector2 operator/(const Vector2 &vector2)
	{
		return Vector2{ this->x / vector2.x, this->y / vector2.y };
	}
};