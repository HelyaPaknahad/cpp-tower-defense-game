#pragma once
#include <SFML/Graphics.hpp>

class Bullet
{
private:
    sf::CircleShape shape;
    sf::Vector2f position;
    sf::Vector2f velocity;
    bool active;
    float speed;
    float radius;
    sf::Color color;

public:
    Bullet(sf::Vector2f startPos, sf::Vector2f targetPos, sf::Color bulletColor = sf::Color::Black);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window) const;
    bool isActive() const;
    sf::Vector2f getPosition() const;
    void deactivate();
};
