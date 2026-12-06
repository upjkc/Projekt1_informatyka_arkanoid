#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
public:

    const float WIDTH = 800.f;//640.f;
    const float HEIGHT = 600.f;//480.f;

    Game();
    //void run();
    void reset();
    bool update(sf::Time dt);
    void render(sf::RenderTarget& target);

private:
    //void processEvents();

    //sf::RenderWindow m_window;//do przeniesienia do main jako zasób globalny
    //sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    //framecounter
    int m_frameCounter = 0;
};

