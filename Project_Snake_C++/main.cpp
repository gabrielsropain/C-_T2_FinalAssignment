#include <SFML/Graphics.hpp>
#include "config.h"
#include "Vec2.h"
#include "Direction.h"
#include "Board.h"
#include "Snake.h"
#include "Food.h"

int main()
{
    //The Board of the game
    Board B; 
    //The Snake itself
    Snake snake;
    Food food;
    //The Window that is going to be used
    sf::RenderWindow window(sf::VideoMode({ WINDOW_W, WINDOW_H }), WINDOW_TITLE);
    //The timer which is going to be used for the "update"
    float timer = 0.0f;
    sf::Clock dt;
    food.RandomCell(snake.body);
    bool isColliding = false;
    sf::Font font;

    if (!font.openFromFile("PressStart2P-Regular.ttf")) {
        LOG("No font");
    }

    font.setSmooth(false);

    sf::Text text(font, "GAME OVER", 24);
    text.setFillColor(sf::Color::White);
    text.setPosition({ 200.f, 200.f });
    
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                    snake.turn(Direction::UP);
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                    snake.turn(Direction::DOWN);
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Right) {
                    snake.turn(Direction::RIGHT);
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Left) {
                    snake.turn(Direction::LEFT);
                }
            }

           
            
        }

        //Update
        sf::Time time = dt.restart();
        timer += time.asSeconds();
        if (timer >= TICK_SECONDS && isColliding != true) {
            
            snake.Step();

            if (snake.body.front() == food.foodPosition ) {
                snake.grow += 1;
                food.RandomCell(snake.body);
            }
            if (snake.body.front().y > (GRID_H - 1) || snake.body.front().x > (GRID_W - 1) || snake.body.front().x < 0 || snake.body.front().y < 0) {
                LOG("Out of range");
                isColliding = true;
            }

            if (snake.HitSelf()) {
                isColliding = true;
            }
            
            if (isColliding) {
                LOG("Stop the game");
            }
            timer -= TICK_SECONDS;

        }

        


        //The creation of the board, the snake and others.
        window.clear();
        B.BoardCreation(window);
        snake.SnakePainting(window);
        food.FoodPainting(window);

        if (isColliding) {
            window.draw(text);
        }
        window.display();
    }

}