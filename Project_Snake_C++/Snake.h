#pragma once
#include <deque>
#include "Vec2.h"
#include "Direction.h"
#include <SFML/Graphics.hpp>
#include "config.h"

class Snake {
public:
	Direction dir = Direction::RIGHT;
	Direction askedDir = Direction::RIGHT;
	std::deque<Vec2i> prevBody;
	
	std::deque<Vec2i> body;
	int grow = 0;

	Snake() {
		Vec2i headOfTheSnake;
		headOfTheSnake.x = GRID_W / 2;
		headOfTheSnake.y = GRID_H / 2;
		Vec2i middleOfTheSnake = headOfTheSnake; 
		middleOfTheSnake.x -= 1;
		Vec2i tailOfTheSnake = middleOfTheSnake;
		tailOfTheSnake.x -= 1;
		body.push_back(headOfTheSnake);
		body.push_back(middleOfTheSnake);
		body.push_back(tailOfTheSnake);
		prevBody = body;
	}

	

	Vec2i nextHead();

	void turn(Direction newDir);

	void Step();

	void SnakePainting(sf::RenderWindow& window, float t);

	bool HitSelf();
};

