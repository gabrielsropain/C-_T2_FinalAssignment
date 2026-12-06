#include <SFML/Graphics.hpp>
#include "config.h"
#include "Vec2.h"
#include "Direction.h"
#include "Board.h"
#include "Snake.h"

int main()
{
    //The Board of the game
    Board B; 
    //The Snake itself
    Snake Snake;
    //The Window that is going to be used
    sf::RenderWindow window(sf::VideoMode({ WINDOW_W, WINDOW_H }), WINDOW_TITLE);
    //The timer which is going to be used for the "update"
    float timer = 0.0f;
    sf::Clock dt;
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        //Update
        sf::Time time = dt.restart();
        timer += time.asSeconds();
        if (timer >= TICK_SECONDS) {
            Snake.Step();
            timer -= TICK_SECONDS;
        }

        //The creation of the board, the snake and others.
        window.clear();
        B.BoardCreation(window);
        Snake.SnakePainting(window);
        window.display();
    }

}