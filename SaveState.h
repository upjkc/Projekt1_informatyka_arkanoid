#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Paletka;
class Pilka;
class Stone;

struct BlockData {
    float x;
    float y;
    int hp;
};

class SaveState {
private:
    sf::Vector2f paddlePosition{ 0.f, 0.f };
    sf::Vector2f ballPosition{ 0.f, 0.f };
    sf::Vector2f ballVelocity{ 0.f, 0.f };
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& paddle, Pilka& ball, std::vector<Stone>& stones, sf::Vector2f blockSize) const;
};