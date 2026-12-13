#pragma once
#include "config.h"
#include "Vec2.h"
#include <SFML/Graphics.hpp>
#include <random>


class Food {
public: 
	Vec2i foodPosition; 

	Food() {
		RandomCell();
	}
	void FoodPainting(sf::RenderWindow& window);

	void RandomCell();


};
