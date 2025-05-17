#pragma once
#include "Map.h"
#include "WaveManager.h"
#include "Balloon.h"
#include "PregnantBalloon.h"
#include "BombMenu.h"
#include "Bullet.h"
#include <SFML/Audio.hpp>

class Game
{
private:
    Map map;
    float tileSize;
    float offsetX;
    float offsetY;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    sf::Texture balloonTexture;
    sf::Texture pregnantBalloonTexture;
    std::map<std::string, int> balloonsToSpawn;
    sf::Text titleText;
    sf::Font font;
    WaveManager waveManager;
    std::vector<Balloon> balloons;
    std::vector<PregnantBalloon> pregnantBalloons;
    sf::Clock clock;
    float spawnInterval = 2.0f;
    float timeSinceLastSpawn = 0.0f;
    int balloonCounter = 0;
    const int PREGNANT_INTERVAL = 4;
    BombMenu bombMenu;
    
    struct PlacedBomb
    {
        BombMenu::BombType type;
        sf::Vector2i tilePos;
        sf::Sprite sprite;
        sf::CircleShape rangeCircle;
        float shootCooldown = 1.5f;
        float timeSinceLastShot = 0.0f;
        float damageRange;
        std::vector<Bullet> bullets;
        sf::Color bulletColor;

        PlacedBomb()
        {
            if (type == BombMenu::BombType::NORMAL)
            {
                bulletColor = sf::Color(255, 165, 0);
            }
            else if (type == BombMenu::BombType::ICE)
            {
                bulletColor = sf::Color(100, 200, 255);
            }
            else
            {
                bulletColor = sf::Color::Red;
            }
        }
    };
    
    std::vector<PlacedBomb> placedBombs;
    sf::Texture bombTexture, iceTexture, normalTexture;
    int score = 30;
    sf::Text scoreText;
    int playerLives = 10;
    sf::Texture heartTexture;
    sf::Sprite heartSprite;
    sf::Text livesText;
    bool isGameOver = false;
    sf::RectangleShape gameOverBackground;
    sf::Text gameOverText;
    bool isGameWon = false;
    sf::RectangleShape winBackground;
    sf::Text winText;
    sf::Music gameMusic;

    Balloon* findBestBombTarget(const sf::Vector2f& bombPos, float range, std::vector<Balloon>& balloons);
    PregnantBalloon* findBestBombTarget(const sf::Vector2f& bombPos, float range, std::vector<PregnantBalloon>& balloons);
    void updateScoreText();
    void damageBalloonsInRange(const sf::Vector2f& center, float range);
    void placeBomb(int x, int y, BombMenu::BombType selectedBomb);
    void spawnBalloons(float deltaTime);
    void updateBalloons(float deltaTime);
    bool allBalloonsSpawned() const;
    std::string chooseBalloonType();
    void startWave(const AttackWave& wave);
    void spawnSingleBalloon(const std::string& type);

public:
    Game();
    void playGameMusic();
    void stopGameMusic();
    void updateLivesDisplay();
    void decreaseLife();
    bool loadMap(const std::string& path);
    bool loadBackground(const std::string& imagePath);
    void update(sf::RenderWindow& window);
    void render(sf::RenderWindow& window);
};
