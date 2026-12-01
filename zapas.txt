#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(sf::VideoMode({ static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT) }), "Arkanoid");
    window.setFramerateLimit(60); // limit fps

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);

    std::vector<Stone> bloki;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ODSTEP = 2.f;
    const float OFFSET_GORA = 50.f;

    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * ODSTEP) / ILOSC_KOLUMN;

    //proceduralne generalowanie mapy/planszy gry
    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            //obliczanie pozycji dla klocka
            float posX = x * (ROZMIAR_BLOKU_X);
            float posY = OFFSET_GORA + y * (ROZMIAR_BLOKU_Y + ODSTEP);
            
            //¿ycie w zale¿noœæi od wiersza
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
           
            //dodanie bloku do wektora
            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

    int frameCounter = 0;

    //g³owna pêtla
    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Sterowanie paletk¹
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

        //odnotowanie zderzenia z paletk¹
        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        for (auto& blok : bloki) {
            if (!blok.isDestroyed()) {
                sf::Vector2f bPos = blok.getPosition();
                sf::Vector2f bSize = blok.getSize();

                float ballX = pilka.getX();
                float ballY = pilka.getY();
                float r = pilka.getRadius();

                // ZnajdŸ najbli¿szy punkt na prostok¹cie bloku do œrodka pi³ki
                float closestX = std::max(bPos.x, std::min(ballX, bPos.x + bSize.x));
                float closestY = std::max(bPos.y, std::min(ballY, bPos.y + bSize.y));

                // Oblicz odleg³oœæ miêdzy œrodkiem pi³ki a tym punktem
                float distX = ballX - closestX;
                float distY = ballY - closestY;
                float distanceSq = (distX * distX) + (distY * distY);

                // Jeœli odleg³oœæ jest mniejsza ni¿ promieñ pi³ki -> nast¹pi³a kolizja
                if (distanceSq < (r * r)) {
                    blok.trafienie();     // trafienie
                    pilka.bounceY();      // Odbij pi³kê pionowo
                    std::cout << "HIT BLOCK!\n";
                    break;                // Przerwij pêtlê(, by obs³u¿yæ tylko (jeden blok na klatkê)
                }
            }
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

        //bloki
        for (const auto& blok : bloki) {
            blok.draw(window);
        }


        window.display();
    }

    return 0;
}