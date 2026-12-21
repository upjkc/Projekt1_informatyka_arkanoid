#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

enum class GameStepStatus {
    Running,
    GameOver,
    Won
};

class Game {
public:

    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;

    Game();

    void reset();
    GameStepStatus update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool areAllBlocksDestroyed() const;


    bool zapiszStan(const std::string& filename) const;
    bool wczytajStan(const std::string& filename);

private:

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    //framecounter
    int m_frameCounter = 0;
};

