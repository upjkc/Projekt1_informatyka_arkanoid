#include <SFML/Graphics.hpp>
#include <iostream>
#include "Paletka.h"
#include "Pilka.h"

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(sf::VideoMode({ static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT) }), "Arkanoid");
    window.setFramerateLimit(60); // limit fps

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);

    int frameCounter = 0;

    //g³owna pêtla
    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Sterowanie paletk¹ (SFML 3 wymaga sf::Keyboard::Key::...)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.moveRight();
        }
        pal.clampToBounds(WIDTH);

        // Aktualizacja pi³ki i kolizji
        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);

        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        // Debug co 15 klatek (æwieræ sekundy przy 60 FPS)
        frameCounter++;
        if (frameCounter % 15 == 0) {
            std::cout << "x=" << pilka.getX()
                << " y=" << pilka.getY()
                << " vx=" << pilka.getVx()
                << " vy=" << pilka.getVy() << std::endl;
        }

        // Sprawdzenie przegranej (pi³ka ca³kowicie poni¿ej dolnej krawêdzi okna)
        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
        }

        // Wyœwietlanie pola gry
        window.clear(sf::Color(20, 20, 30));
        pal.draw(window);
        pilka.draw(window);
        window.display();
    }

    return 0;
}