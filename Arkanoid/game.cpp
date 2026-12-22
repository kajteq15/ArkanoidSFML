#include "Game.h"
#include <iostream>
#include <algorithm>

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
    m_pilka(400.f, 350.f, 4.f, -3.f, 8.f),
    m_klatka(0),
    m_gameOver(false),
    m_punkty(0)
{
    reset();
}

void Game::reset() {
    m_paletka.setPosition({ 400.f, 550.f });
    m_pilka.reset({ 400.f, 350.f }, { 4.f, -3.f });
    m_klatka = 0;
    m_gameOver = false;
    m_punkty = 0;

    m_bloki.clear();
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (m_width - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);
            int L = (y <= 1) ? 3 : (y <= 3) ? 2 : 1;
            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(m_width);

    m_pilka.move();
    m_pilka.collideWalls(m_width, m_height);

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    sf::FloatRect ballBounds = m_pilka.getGlobalBounds();
    for (auto& stone : m_bloki) {
        sf::FloatRect overlap;
        if (!stone.isDestroyed() && stone.getGlobalBounds().intersects(ballBounds, overlap)) {
            stone.trafienie();
            m_punkty += 10;
            if (overlap.width < overlap.height) {
                m_pilka.bounceX();
            }
            else {
                m_pilka.bounceY();
            }
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s) {
            return s.isDestroyed();
            }),
        m_bloki.end()
    );

    m_klatka++;
    if (m_klatka % 5 == 0) {
        std::cout << "x=" << m_pilka.getX2() << " y=" << m_pilka.getY2()
            << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
    }

    if (m_bloki.empty()) {
        std::cout << "WYGRANA! WSZYSTKIE BLOKI ZBITE. Wynik: " << m_punkty << " pkt\n";
        m_gameOver = true;
    }
    else if (m_pilka.getY2() - m_pilka.getRadius() > m_height) {
        std::cout << "MISS! KONIEC GRY. Wynik: " << m_punkty << " pkt\n";
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    for (auto& stone : m_bloki) {
        stone.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::isGameOver() const {
    return m_gameOver;
}

int Game::getPunkty() const {
    return m_punkty;
}

Paletka& Game::getPaletka() {
    return m_paletka;
}

Pilka& Game::getPilka() {
    return m_pilka;
}

std::vector<Stone>& Game::getBloki() {
    return m_bloki;
}