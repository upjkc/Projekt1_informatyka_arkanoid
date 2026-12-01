#include <vector>
#include <SFML/System/Vector2.hpp>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};


class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:

    void capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones) {
        


        blocks.clear();
        blocks.reserve(stones.size());

        for (const auto& stone : stones) {
            sf::Vector2f pos = stone.getPosition();
            blocks.push_back({pos.x, pos.y, stone.getHP()});
        }
    }

    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition() const { return ballPosition; }
    sf::Vector2f getBallVelocity() const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
};