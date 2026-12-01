#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Menu.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu((float)window.getSize().x, (float)window.getSize().y);
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == GameState::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            currentState = GameState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                        {
                            currentState = GameState::Scores;
                            std::cout << "Ostatnie wyniki (nacisnij ESC aby wrocic)\n";
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            currentState = GameState::Exiting;
                        }
                    }
                }
                else if (currentState == GameState::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = GameState::Menu;
                    }
                }
                else if (currentState == GameState::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

        sf::Time dt = deltaClock.restart();

        if (currentState == GameState::Playing)
        {
            game.update(dt);
            if (game.isKoniecGry())
            {
                currentState = GameState::Exiting;
            }
        }

        if (currentState == GameState::Exiting)
        {
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == GameState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == GameState::Playing)
        {
            game.render(window);
        }

        window.display();
    }

    return 0;
}
