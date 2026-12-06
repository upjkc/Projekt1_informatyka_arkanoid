#include "Game.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
    m_pilka(320.f, 200.f, 4.f, 3.f, 8.f)
{
    reset(); // reset przy starcie
}

void Game::reset() {
    // Reset pozycji paletki i pi³ki
    m_paletka = Paletka(320.f, 440.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(320.f, 200.f, 4.f, 3.f, 8.f);

    // Czyszczenie i ponowne generowanie bloków
    m_bloki.clear();

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ODSTEP = 2.f;
    const float OFFSET_GORA = 50.f;

    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * ODSTEP) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X);
            float posY = OFFSET_GORA + y * (ROZMIAR_BLOKU_Y + ODSTEP);

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

//void Game::run() {
//    while (m_window.isOpen()) {
//        sf::Time dt = m_deltaClock.restart();
//        processEvents();
//        update(dt);
//        render();
//    }
//}

//void Game::processEvents() {
//    while (const std::optional event = m_window.pollEvent()) {
//        if (event->is<sf::Event::Closed>()) {
//            m_window.close();
//        }
//    }
//}

bool Game::update(sf::Time dt) {
    // Sterowanie paletk¹
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    // Aktualizacja pi³ki i kolizji
    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    // Odnotowanie zderzenia z paletk¹
    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    // Kolizje z blokami
    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            sf::Vector2f bPos = blok.getPosition();
            sf::Vector2f bSize = blok.getSize();

            float ballX = m_pilka.getX();
            float ballY = m_pilka.getY();
            float r = m_pilka.getRadius();

            float closestX = std::max(bPos.x, std::min(ballX, bPos.x + bSize.x));
            float closestY = std::max(bPos.y, std::min(ballY, bPos.y + bSize.y));

            float distX = ballX - closestX;
            float distY = ballY - closestY;
            float distanceSq = (distX * distX) + (distY * distY);

            if (distanceSq < (r * r)) {
                blok.trafienie();
                m_pilka.bounceY();
                std::cout << "HIT BLOCK!\n";
                break;
            }
        }
    }

    // Debug co 15 klatek
    m_frameCounter++;
    if (m_frameCounter % 15 == 0) {
        std::cout << "x=" << m_pilka.getX()
            << " y=" << m_pilka.getY()
            << " vx=" << m_pilka.getVx()
            << " vy=" << m_pilka.getVy() << std::endl;
    }

    // Sprawdzenie przegranej
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        //m_window.close();
        return false;
    }
    return true;
}

void Game::render(sf::RenderTarget& target) {
    //m_window.clear(sf::Color(20, 20, 30));
    m_paletka.draw(target);
    m_pilka.draw(target);

    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }

    //m_window.display();
}