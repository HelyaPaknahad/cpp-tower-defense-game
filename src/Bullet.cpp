#include "Bullet.h"
#include <math.h>

Bullet::Bullet(sf::Vector2f startPos, sf::Vector2f targetPos, sf::Color bulletColor)
    : position(startPos), active(true), speed(900.0f), radius(6.0f), color(bulletColor)
{
    shape.setRadius(radius);
    shape.setFillColor(color);
    shape.setOrigin(radius, radius);
    sf::Vector2f direction = targetPos - startPos;
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0)
    {
        direction /= length;
    }
    velocity = direction * speed;
}

void Bullet::update(float deltaTime)
{
    if (!active)
        return;
    position += velocity * deltaTime;
    shape.setPosition(position);
}

void Bullet::draw(sf::RenderWindow& window) const
{
    if (active)
    {
        window.draw(shape);
    }
}

bool Bullet::isActive() const { return active; }

sf::Vector2f Bullet::getPosition() const { return position; }

void Bullet::deactivate() { active = false; }
