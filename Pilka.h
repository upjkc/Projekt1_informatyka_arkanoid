#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float x, float y, float vx, float vy, float radius);

    void reset(sf::Vector2f pos, sf::Vector2f vel);
    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    void draw(sf::RenderTarget& target);


    // Gettery
    float getX() const;
    float getY() const;
    float getVx() const;
    float getVy() const;
    float getRadius() const;
};