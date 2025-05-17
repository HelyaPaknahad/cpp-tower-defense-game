#include "Balloon.h"
#include <math.h>

Balloon::Balloon(sf::Texture& texture, const std::vector<sf::Vector2f>& path, float speed, float tileSize,
                 float offsetX, float offsetY)
    : path(path), offsetX(offsetX), offsetY(offsetY), sprite(texture), speed(speed), currentTargetIdx(1)
{
    sf::Vector2u textureSize = texture.getSize();
    sprite.setOrigin(textureSize.x / 2.0f, textureSize.y / 2.0f);
    sprite.setScale(
        tileSize / textureSize.x,
        tileSize / textureSize.y);
    sprite.setPosition(path[0]);
}

bool Balloon::reachedEnd() const
{
    return currentTargetIdx >= path.size() && !hasBeenCounted;
}

void Balloon::markCounted()
{
    hasBeenCounted = true;
}

void Balloon::setSpritePosition(sf::Vector2f pos)
{
    sprite.setPosition(pos);
}

void Balloon::freeze()
{
    if (canBeFrozen)
    {
        isFrozen = true;
        frozenTime = 0.0f;
        canBeFrozen = false;
    }
}

bool Balloon::isBalloonFrozen() const { return isFrozen; }

void Balloon::update(float deltaTime)
{
    if (isFrozen)
    {
        frozenTime += deltaTime;
        if (frozenTime >= frozenDuration)
        {
            isFrozen = false;
        }
        return;
    }

    if (currentTargetIdx >= path.size())
        return;

    sf::Vector2f target = path[currentTargetIdx];
    target.x += offsetX;
    target.y += offsetY;
    sf::Vector2f currentPos = sprite.getPosition();
    sf::Vector2f direction = target - currentPos;
    float distance = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (distance <= speed * deltaTime)
    {
        sprite.setPosition(target);
        currentTargetIdx++;
    }
    else
    {
        direction /= distance;
        sprite.move(direction * speed * deltaTime);
    }
}

bool Balloon::canFreeze() const { return canBeFrozen; }

sf::Vector2f Balloon::getPosition() const
{
    return sprite.getPosition();
}

void Balloon::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}

int Balloon::getCurrentPathIndex() const { return currentTargetIdx; }

void Balloon::setCurrentPathIndex(int idx) { currentTargetIdx = idx; }
