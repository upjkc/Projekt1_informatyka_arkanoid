#include "SaveState.h"
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include <fstream>
#include <iostream>

//Pobiera stan obiektów z gry (pi³ka, paletka, kamienie)
void SaveState::capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones) {
    paddlePosition = { paddle.getX(), paddle.getY() };
    ballPosition = { ball.getX(), ball.getY() };
    ballVelocity = { ball.getVx(), ball.getVy() };

    //czyœci dane kamieni
    blocks.clear();
    //rezerwa pamiêci
    blocks.reserve(stones.size());

    //pêtla przechodzi przez bloki na planszy i zapisje ich dane
    for (const auto& stone : stones) {
        sf::Vector2f pos = stone.getPosition();
        //jeœli blok zniszczony zapisz 0 HP a jeœli nie jest zniszczony zapisz aktualne hp
        int hp = stone.isDestroyed() ? 0 : stone.getHP();
        blocks.push_back({ pos.x, pos.y, hp });
    }
}

//zapis do pliku zapis.txt
bool SaveState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
        << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    //zapis pozycji i hp kamieni
    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}



//wczytywanie stanu z pliku tekstowego
bool SaveState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    //zmienne pomocnicze
    std::string label;
    sf::Vector2f loadedPaddlePos;
    sf::Vector2f loadedBallPos;
    sf::Vector2f loadedBallVel;
    int blocksCount = 0;

    //Sprawdzenie etykiet
    if (!(file >> label >> loadedPaddlePos.x >> loadedPaddlePos.y) || label != "PADDLE") {
        return false;
    }
    if (!(file >> label >> loadedBallPos.x >> loadedBallPos.y >> loadedBallVel.x >> loadedBallVel.y) || label != "BALL") {
        return false;
    }
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0) {
        return false;
    }

    //wczytanie kamieni do tymczasowego wektora
    std::vector<BlockData> loadedBlocks;
    loadedBlocks.reserve(static_cast<size_t>(blocksCount));

    for (int i = 0; i < blocksCount; ++i) {
        float x = 0.f, y = 0.f;
        int hp = 0;
        if (!(file >> x >> y >> hp)) {
            return false;
        }
        loadedBlocks.push_back({ x, y, hp });
    }

    //przypisanie do w³aœciwych zmiennych z tych pomocniczych
    paddlePosition = loadedPaddlePos;
    ballPosition = loadedBallPos;
    ballVelocity = loadedBallVel;
    blocks = std::move(loadedBlocks);

    file.close();
    return true;
}

//odtwarzanie stanu gry
void SaveState::apply(Paletka& paddle, Pilka& ball, std::vector<Stone>& stones, sf::Vector2f blockSize) const {
    //przywracanie pozycji paletki i pozycji + prêdkoœci pi³ki
    paddle.setPosition(paddlePosition);
    ball.reset(ballPosition, ballVelocity);

    //czyszczenie i dodawanie bloków na nowo
    stones.clear();
    stones.reserve(blocks.size());
    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
        //jeœli blok ma 0 hp to oznaczamy jako zniszczony
        if (data.hp <= 0) {
            stones.back().trafienie();
        }
    }
}