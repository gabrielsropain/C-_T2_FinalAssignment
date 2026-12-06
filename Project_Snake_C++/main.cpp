#include <SFML/Graphics.hpp>
#include "config.h"
#include "Vec2.h"
#include "Direction.h"
#include "Board.h"
#include "Snake.h"

int main()
{
    Board B;
    Snake Snake;


    sf::RenderWindow window(sf::VideoMode({ WINDOW_W, WINDOW_H }), WINDOW_TITLE);
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);
  

    
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        B.BoardCreation(window);
        Snake.SnakePainting(window);
        //window.draw(shape);
        window.display();
    }

}