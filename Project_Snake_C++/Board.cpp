#include "Board.h"


void Board::BoardCreation(sf::RenderWindow& window) {
	sf::RectangleShape rectangle({});
	rectangle.setSize({ CELL_SIZE - CELL_GAP , CELL_SIZE - CELL_GAP });
	rectangle.setFillColor(sf::Color::Magenta);


	
	for (float row = 0; row < GRID_H; row++) {
		for (float col = 0; col < GRID_W; col++) {
			rectangle.setPosition({ col * CELL_SIZE, row* CELL_SIZE});
			window.draw(rectangle);
		}
		
		
	}

	
}