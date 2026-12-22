#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy, float Sszerokosc, float Swysokosc, float Spredkosc) {
        x = sx;
        y = sy;
        szerokosc = Sszerokosc;
        wysokosc = Swysokosc;
        predkosc = Spredkosc;

        shape.setSize({ szerokosc, wysokosc });
        shape.setOrigin(szerokosc / 2.f, wysokosc / 2.f);
        shape.setPosition(x, y);
        shape.setFillColor(sf::Color::Red);
    }

    void setPosition(sf::Vector2f pos) {
        x = pos.x;
        y = pos.y;
        shape.setPosition(x, y);
    }

    void moveLeft() {
        x -= predkosc;
        shape.setPosition(x, y);
    }

    void moveRight() {
        x += predkosc;
        shape.setPosition(x, y);
    }

    void clampToBounds(float width) {
        float pszer = szerokosc / 2.f;
        if (x - pszer < 0.f) {
            x = pszer;
            shape.setPosition(x, y);
        }
        else if (x + pszer > width) {
            x = width - pszer;
            shape.setPosition(x, y);
        }
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};