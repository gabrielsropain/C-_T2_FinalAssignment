#pragma once
#include "config.h"
#include "Vec2.h"
#include <SFML/Graphics.hpp>
#include <random>
#include "Snake.h"
#include <deque>


class Food 
{
public: 
	Vec2i foodPosition; 

	void FoodPainting(sf::RenderWindow& window);

	void RandomCell(const std::deque<Vec2i>& body);


};
