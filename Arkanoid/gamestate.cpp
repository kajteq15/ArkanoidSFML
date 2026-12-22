#include "GameState.h"
#include <fstream>

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones) {
    paddlePosition = { p.getX(), p.getY() };
    ballPosition = { b.getX2(), b.getY2() };
    ballVelocity = { b.getVx(), b.getVy() };

    blocks.clear();
    for (const auto& s : stones) {
        if (!s.isDestroyed() && s.getHP() > 0) {
            blocks.push_back({ s.getPosition().x, s.getPosition().y, s.getHP() });
        }
    }
}

bool GameState::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
        << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    bool ok = file.good();
    file.close();
    return ok;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string label;

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE")
        return false;

    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL")
        return false;

    int blocksCount = 0;
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0)
        return false;

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp))
            return false;
        blocks.push_back({ x, y, hp });
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones) {
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    stones.clear();
    const float WIDTH = 800.f;
    const int ILOSC_KOLUMN = 6;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);

    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}