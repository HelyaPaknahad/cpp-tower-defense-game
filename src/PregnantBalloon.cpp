#include "PregnantBalloon.h"
#include <math.h>

PregnantBalloon::PregnantBalloon(sf::Texture& texture, const std::vector<sf::Vector2f>& path, float speed, float tileSize)
    : sprite(texture), path(path), speed(speed), currentTargetIdx(1)
{
    sf::Vector2u textureSize = texture.getSize();
    sprite.setOrigin(textureSize.x / 2.0f, textureSize.y / 2.0f);
    sprite.setScale(
        tileSize / textureSize.x,
        tileSize / textureSize.y);
    sprite.setPosition(path[0]);
}

bool PregnantBalloon::reachedEnd() const
{
    return currentTargetIdx >= path.size() && !hasBeenCounted;
}

void PregnantBalloon::markCounted()
{
    hasBeenCounted = true;
}

void PregnantBalloon::setSpritePosition(sf::Vector2f pos)
{
    sprite.setPosition(pos);
}

void PregnantBalloon::freeze()
{
    if (canBeFrozen)
    {
        isFrozen = true;
        frozenTime = 0.0f;
        canBeFrozen = false;
    }
}

bool PregnantBalloon::isBalloonFrozen() const { return isFrozen; }

void PregnantBalloon::update(float deltaTime)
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

bool PregnantBalloon::canFreeze() const { return canBeFrozen; }

sf::Vector2f PregnantBalloon::getPosition() const
{
    return sprite.getPosition();
}

void PregnantBalloon::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}

int PregnantBalloon::getCurrentPathIndex() const { return currentTargetIdx; }

void PregnantBalloon::setCurrentPathIndex(int idx) { currentTargetIdx = idx; }
