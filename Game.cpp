#include "Game.h"
#include "SaveState.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
    m_pilka(400.f, 300.f, 4.f, 3.f, 8.f)
{
    reset(); // reset przy starcie
}

bool Game::zapiszStan(const std::string& filename) const {
    SaveState state;
    state.capture(m_paletka, m_pilka, m_bloki);
    return state.saveToFile(filename);
}

bool Game::wczytajStan(const std::string& filename) {
    SaveState state;
    if (!state.loadFromFile(filename)) {
        return false;
    }

    const int ILOSC_KOLUMN = 6;
    const float ODSTEP = 2.f;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * ODSTEP) / ILOSC_KOLUMN;

    state.apply(m_paletka, m_pilka, m_bloki, sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y));
    return true;
}

void Game::reset() {

    // Reset pozycji paletki i pi³ki
    m_paletka = Paletka(320.f, 440.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(400.f, 300.f, 4.f, 3.f, 8.f);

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

bool Game::areAllBlocksDestroyed() const { //sprawdzenie czy bloki zosta³y zniszczone

    if (m_bloki.empty()) {
        return true;
    }
    for (const auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            return false;
        }
    }
    return true;
}


GameStepStatus Game::update(sf::Time dt) {
    (void)dt;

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

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    //
    // Kolizje z blokami
    for (auto& blok : m_bloki) { // pêtla zakresowa for (auto& blok : m_bloki) -> iteracja po wektorze. & - jest ¿eby zmieniaæ stan konkretnego bloku a nie jego kopii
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

    // Sprawdzenie wygranej po zbiciu wszystkich kamieni
    if (areAllBlocksDestroyed()) {
        std::cout << "WIN! WYGRANA\n";
        return GameStepStatus::Won;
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
        return GameStepStatus::GameOver;
    }

    return GameStepStatus::Running;
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);

    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }

}