#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"

class Pilka {
private:
    float x2;
    float y2;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float sx2, float sy2, float svx, float svy, float sradius) {
        x2 = sx2;
        y2 = sy2;
        vx = svx;
        vy = svy;
        radius = sradius;

        shape.setRadius(radius);
        shape.setOrigin(radius, radius);
        shape.setPosition(x2, y2);
        shape.setFillColor(sf::Color::White);
    }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x2 = pos.x;
        y2 = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition(x2, y2);
    }

    void move() {
        x2 += vx;
        y2 += vy;
        shape.setPosition(x2, y2);
    }

    void bounceX() {
        vx = -vx;
    }

    void bounceY() {
        vy = -vy;
    }

    void collideWalls(float width, float height) {
        (void)height;

        if (x2 - radius <= 0.f) {
            x2 = radius;
            bounceX();
            shape.setPosition(x2, y2);
        }
        else if (x2 + radius >= width) {
            x2 = width - radius;
            bounceX();
            shape.setPosition(x2, y2);
        }

        if (y2 - radius <= 0.f) {
            y2 = radius;
            bounceY();
            shape.setPosition(x2, y2);
        }
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        bool wZakresieX = (x2 >= palX - palW / 2.f) && (x2 <= palX + palW / 2.f);
        bool dotykaGory = ((y2 + radius) >= (palY - palH / 2.f)) && ((y2 - radius) < (palY - palH / 2.f));

        if (wZakresieX && dotykaGory && vy > 0.f) {
            vy = -std::abs(vy);
            y2 = (palY - palH / 2.f) - radius;
            shape.setPosition(x2, y2);
            return true;
        }
        return false;
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    sf::FloatRect getGlobalBounds() const { return shape.getGlobalBounds(); }
    float getX2() const { return x2; }
    float getY2() const { return y2; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};