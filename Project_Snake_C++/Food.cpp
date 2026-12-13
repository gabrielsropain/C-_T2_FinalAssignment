#include "Food.h"

void Food::FoodPainting(sf::RenderWindow& window) {
	sf::CircleShape octagon(CELL_SIZE / 2);
	octagon.setFillColor(sf::Color::Yellow);
	float x = static_cast<float>(foodPosition.x);
	float y = static_cast<float>(foodPosition.y);
	octagon.setPosition({ x * CELL_SIZE, y * CELL_SIZE });
	window.draw(octagon);
}

void Food::RandomCell() {
	static std::mt19937 engine(std::random_device{}());
	std::uniform_int_distribution<int> height(0, GRID_H - 1);
	std::uniform_int_distribution<int> width(0, GRID_W - 1);
	foodPosition.y = height(engine);
	foodPosition.x = width(engine);
}