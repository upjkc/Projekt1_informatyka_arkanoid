#include "Pilka.h"
#include <cmath>

Pilka::Pilka(float x, float y, float vx, float vy, float radius)
    : x(x), y(y), vx(vx), vy(vy), radius(radius)
{
    shape.setRadius(radius);
    shape.setOrigin({ radius, radius });
    shape.setPosition({ x, y });
    shape.setFillColor(sf::Color(255, 255, 255));
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({ x, y });
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({ x, y });
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}

void Pilka::collideWalls(float width, float height) {
    // Lewa œciana
    if (x - radius <= 0.f) {
        x = radius;
        bounceX();
    }
    // Prawa œciana
    else if (x + radius >= width) {
        x = width - radius;
        bounceX();
    }

    // Sufit
    if (y - radius <= 0.f) {
        y = radius;
        bounceY();
    }

    shape.setPosition({ x, y });
}

bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    bool wZakresieX = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
    bool kolizjaGora = ((y + radius) >= (palY - palH / 2.f)) && ((y - radius) < (palY - palH / 2.f));

    if (wZakresieX && kolizjaGora) {
        vy = -std::abs(vy);
        y = (palY - palH / 2.f) - radius;
        shape.setPosition({ x, y });
        return true;
    }

    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}



float Pilka::getX() const { return x; }
float Pilka::getY() const { return y; }
float Pilka::getVx() const { return vx; }
float Pilka::getVy() const { return vy; }
float Pilka::getRadius() const { return radius; }
