#include <SFML/Graphics.hpp>
#include "config.h"
#include "Vec2.h"
#include "Direction.h"
#include "Board.h"
#include "Snake.h"
#include "Food.h"
#include "MathUtils.h"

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
    sf::Text text2(font, "PRESS R TO RESTART", 16);
    text.setFillColor(sf::Color(235, 80, 70));
    text.setPosition({ 200.f, 200.f });
    text2.setFillColor(sf::Color(235, 80, 70));
    text2.setPosition({ 160.f, 250.f });
    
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

            if (isColliding) {
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::R) {
                        Snake newSnake;
                        snake = newSnake;
                        food.RandomCell(snake.body);
                        isColliding = false;
                        sf::Time time = dt.restart();
                        timer = 0.0f;
                    }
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
        window.clear(sf::Color(45, 50, 60));
        B.BoardCreation(window);
        float t = timer / TICK_SECONDS;
        if (t > 1.0f || isColliding) {
            t = 1.0f;
        }
        snake.SnakePainting(window, t);
        food.FoodPainting(window);

        if (isColliding) {
            window.draw(text);
            window.draw(text2);
        }
        window.display();
    }

}