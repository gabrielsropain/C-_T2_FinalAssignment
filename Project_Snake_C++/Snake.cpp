#include "Snake.h"

Vec2i Snake::nextHead() {
	return body.front() + DirectionToAValue(dir);
}

