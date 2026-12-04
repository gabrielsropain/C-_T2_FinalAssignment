#pragma once
#include "Vec2.h"

//The enum responsible for the Direction of the snake
enum class Direction {
	UP, 
	DOWN,
	LEFT, 
	RIGHT
};

//The function that is responsible for givin the opposit of the current direction.
inline Direction operator!(Direction d) 
{
	switch (d) {
		case Direction::UP:   return Direction::DOWN;
		case Direction::DOWN:	return Direction::UP;
		case Direction::LEFT: return Direction::RIGHT;
		case Direction::RIGHT: return Direction::LEFT;
		default:		return Direction::UP;
	}
}
//Giving the enum values a direction in the space
inline Vec2i DirectionToAValue(Direction d) {
	Vec2i c;
	switch (d) {
	case Direction::UP:
		c.x = 0;
		c.y = -1;
		return c;
	case Direction::DOWN:
		c.x = 0;
		c.y = 1;
		return c;
	case Direction::LEFT:
		c.x = -1;
		c.y = 0;
		return c;
	case Direction::RIGHT:
		c.x = 1;
		c.y = 0;
		return c;
	default: 
		c.x = 0;
		c.y = -1;
	}
}
