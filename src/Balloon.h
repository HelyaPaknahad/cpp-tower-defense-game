#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Balloon
{
private:
    std::vector<sf::Vector2f> path;
    int currentTargetIdx;
    float speed;
    sf::Sprite sprite;
    bool isFrozen = false;
    bool canBeFrozen = true;
    float frozenTime = 0.0f;
    float frozenDuration = 5.0f;
    bool hasBeenCounted = false;
    float offsetX, offsetY;

public:
    Balloon(sf::Texture& texture, const std::vector<sf::Vector2f>& path, float speed, float tileSize,
            float offsetX = 0.0f, float offsetY = 0.0f);
    bool reachedEnd() const;
    void markCounted();
    void setSpritePosition(sf::Vector2f pos);
    void freeze();
    bool isBalloonFrozen() const;
    void update(float deltaTime);
    bool canFreeze() const;
    sf::Vector2f getPosition() const;
    void draw(sf::RenderWindow& window);
    int getCurrentPathIndex() const;
    void setCurrentPathIndex(int idx);
};
