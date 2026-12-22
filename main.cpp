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
//
//  maszyna stanów deklaracja (Stany dla menu, rozgrywki, przegranej, wygranej, dzia³ania)

enum class GameState { Menu, Playing, GameOver, Won, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // Inicjalizacja gry

    //Text wyœwietlany przy wygranej/przegranej
    //---------------------------------
    sf::Font endFont;
    bool hasEndFont = endFont.openFromFile("arial.ttf");

    sf::Text gameOverText(endFont, "Przegrana", 64);
    sf::Text gameWinText(endFont, "Wygrana", 64);
    //---------------------------------

    //GameState currentState = GameState::Menu;
    //sf::Clock deltaClock;

    if (hasEndFont)
    {
        gameOverText.setFillColor(sf::Color::Red);
        sf::FloatRect goBounds = gameOverText.getLocalBounds();
        gameOverText.setOrigin({ goBounds.position.x + goBounds.size.x / 2.f,
                                goBounds.position.y + goBounds.size.y / 2.f });
        gameOverText.setPosition({ window.getSize().x / 2.f, window.getSize().y / 2.f });


        gameWinText.setFillColor(sf::Color::Green);
        sf::FloatRect winBounds = gameWinText.getLocalBounds();
        gameWinText.setOrigin({ winBounds.position.x + winBounds.size.x / 2.f,
                               winBounds.position.y + winBounds.size.y / 2.f });
        gameWinText.setPosition({ window.getSize().x / 2.f, window.getSize().y / 2.f });
    }

    GameState currentState = GameState::Menu;
    float endScreenTimer = 0.f;
    const float END_SCREEN_DURATION = 2.5f; // czas trwania ekranu koñcowego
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
                            std::cout << "Wczytuje gre..." << std::endl;
                            if (game.wczytajStan("zapis.txt"))
                            {
                                currentState = GameState::Playing;
                            }
                            else
                            {
                                std::cout << "Blad: nie udalo sie wczytac pliku zapis.txt!" << std::endl;
                            }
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
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        if (game.zapiszStan("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!" << std::endl;
                        }
                        else
                        {
                            std::cout << "Blad: nie udalo sie zapisac gry!" << std::endl;
                        }
                    }
                }
                else if (currentState == GameState::GameOver || currentState == GameState::Won)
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
            GameStepStatus status = game.update(dt);
            if (status == GameStepStatus::GameOver)
            {
                endScreenTimer = END_SCREEN_DURATION;
                currentState = GameState::GameOver;
            }
            else if (status == GameStepStatus::Won)
            {
                endScreenTimer = END_SCREEN_DURATION;
                currentState = GameState::Won;
            }
        }
        else if (currentState == GameState::GameOver || currentState == GameState::Won)
        {
            endScreenTimer -= dt.asSeconds();
            if (endScreenTimer <= 0.f)
            {
                currentState = GameState::Menu;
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
        else if (currentState == GameState::GameOver)
        {
            if (hasEndFont)
            {
                window.draw(gameOverText);
            }
        }
        else if (currentState == GameState::Won)
        {
            if (hasEndFont)
            {
                window.draw(gameWinText);
            }
        }

        window.display();
    }

    return 0;
}


