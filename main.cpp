#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Game.h"
#include "Menu.h"

void myDelay(int opoznienie)
{
    sf::Clock zegar;
    sf::Time czas;
    while (1)
    {
        czas = zegar.getElapsedTime();
        if (czas.asMilliseconds() > opoznienie)
        {
            zegar.restart();
            break;
        }
    }
}

//  maszyna stanów deklaracja
enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // Inicjalizacja gry

    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    //G³ówna pêtla------------------------------------------------------------------------------------------------------------------------
    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        // Obs³uga zdarzeñ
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
                        myDelay(250);
                        menu.przesunG();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        myDelay(250);
                        menu.przesunD();
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            std::cout << "Uruchamiam gre..." << std::endl;
                            game.reset(); // Resetuje stan gry, bloki i pozycjê pi³ki
                            currentState = GameState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                        {
                            std::cout << "Najlepsze wyniki..." << std::endl;
                            currentState = GameState::Scores;
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            std::cout << "Koniec gry..." << std::endl;
                            currentState = GameState::Exiting;
                            window.close();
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

        // Logika gry aktualizowana w stanie Playing
        if (currentState == GameState::Playing)
        {
            if (!game.update(dt))
            {
                currentState = GameState::Menu; // Powrót do menu po przegranej
            }
        }

        // Rysowanie
        window.clear(sf::Color(20, 20, 30));

        if (currentState == GameState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == GameState::Playing)
        {
            game.render(window);
        }
        else if (currentState == GameState::Scores)
        {
            //  ekran wyników mo¿e kiedys
        }

        window.display();
    }

    return 0;
}



//#include "Game.h"
//
//int main()
//{
//    Game game;
//    game.run();
//    return 0;
//}