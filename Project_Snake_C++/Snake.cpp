#include "Snake.h"

Vec2i Snake::nextHead() {
	return body.front() + DirectionToAValue(dir);
}


void Snake::SnakePainting(sf::RenderWindow& window, float t) {
	for (int amount = 0; amount < body.size(); ++amount) {
		sf::CircleShape circle(CELL_SIZE / 2);
		if (amount == 0) {
			circle.setFillColor(sf::Color(90, 220, 110));
		}
		else {
			circle.setFillColor(sf::Color(40, 160, 75));
		}
		Vec2i b = body[amount];
		Vec2i a = (amount < prevBody.size()) ? prevBody[amount] : body[amount];
		float x = (a.x + (b.x - a.x) * t) * CELL_SIZE;
		float y = (a.y + (b.y - a.y) * t) * CELL_SIZE;
		circle.setPosition({ x, y });
		window.draw(circle);

	}
}

void Snake::Step() {
	prevBody = body;
	dir = askedDir;
	body.push_front(nextHead());
	if (grow > 0) {
		grow -= 1;
	}
	else {
		body.pop_back();
	}
}

void Snake::turn(Direction newDir) {
	if (newDir == !dir) return;

	askedDir = newDir;
	
}

bool Snake::HitSelf() {
	
	for (int i = 1; i < body.size(); i++) {
		if (body.front().x == body[i].x && body.front().y == body[i].y) {
			LOG("Collision with self.");
			return true;
		}
	}
	return false;
}