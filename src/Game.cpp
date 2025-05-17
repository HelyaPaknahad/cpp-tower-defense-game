#include "Game.h"
#include "WaveManager.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <math.h>
#include <queue>

using namespace std;
using namespace sf;

vector<Vector2f> extractPath(const vector<string> &grid, float tileSize, float offsetX, float offsetY)
{
    int rows = grid.size();
    int cols = grid[0].size();

    Vector2i start, end;
    for (int y = 0; y < rows; ++y)
        for (int x = 0; x < cols; ++x)
        {
            if (grid[y][x] == 'S')
                start = {x, y};
            if (grid[y][x] == 'F')
                end = {x, y};
        }

    vector<Vector2i> allDirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    Vector2i prevDir = {0, 0};
    for (auto dir : allDirs)
    {
        Vector2i neighbor = start + dir;
        if (neighbor.x >= 0 && neighbor.x < cols &&
            neighbor.y >= 0 && neighbor.y < rows &&
            (grid[neighbor.y][neighbor.x] == '0' || grid[neighbor.y][neighbor.x] == 'F'))
        {
            prevDir = dir;
            break;
        }
    }

    if (prevDir == Vector2i(0, 0))
    {
        cerr << "No valid initial direction from Start!" << endl;
        return {};
    }

    vector<Vector2f> path;
    Vector2i current = start;
    path.push_back(Vector2f(
        offsetX + current.x * tileSize + tileSize / 2.0f,
        offsetY + current.y * tileSize + tileSize / 2.0f));

    while (current != end)
    {
        Vector2i next;
        bool moved = false;

        vector<Vector2i> directions = {
            prevDir,
            {-prevDir.y, prevDir.x},
            {prevDir.y, -prevDir.x},
            {-prevDir.x, -prevDir.y}};

        for (auto dir : directions)
        {
            Vector2i candidate = current + dir;
            if (candidate.x >= 0 && candidate.x < cols &&
                candidate.y >= 0 && candidate.y < rows &&
                (grid[candidate.y][candidate.x] == '0' || grid[candidate.y][candidate.x] == 'F'))
            {
                next = candidate;
                prevDir = dir;
                moved = true;
                break;
            }
        }

        if (!moved)
        {
            cerr << "Path blocked unexpectedly!" << endl;
            break;
        }

        current = next;
        path.push_back(Vector2f(
            offsetX + current.x * tileSize + tileSize / 2.0f,
            offsetY + current.y * tileSize + tileSize / 2.0f));
    }

    return path;
}




void Game::updateScoreText()
    {
        scoreText.setString(to_string(score));
    }
    Game::Game() : waveManager()
    {
        if (!heartTexture.loadFromFile("assets/heart/heart.png"))
        {
            cerr << "Failed to load heart texture!" << endl;
        }

        if (!balloonTexture.loadFromFile("assets/balloons/sade.png"))
        {
            cerr << "Failed to load balloon texture!" << endl;
        }

        if (!pregnantBalloonTexture.loadFromFile("assets/balloons/bardar.png"))
        {
            cerr << "Failed to load pregnant balloon texture!" << endl;
        }

        if (!font.loadFromFile("assets/fonts/font.ttf"))
        {
            cerr << "Failed to load font!" << endl;
        }

        if (!gameMusic.openFromFile("assets/music/gameMusic.ogg"))
        {
            cerr << "Failed to load music!" << endl;
        }
        gameMusic.setLoop(true);
        titleText.setFont(font);
        titleText.setString("Round ");
        titleText.setCharacterSize(60);
        titleText.setFillColor(sf::Color::White);
        titleText.setStyle(sf::Text::Bold);
        titleText.setPosition(750, 20);
        heartSprite.setTexture(heartTexture);
        heartSprite.setScale(0.4f, 0.4f);
        heartSprite.setPosition(310, 10);
        livesText.setFont(font);
        livesText.setString("10");
        livesText.setCharacterSize(40);
        livesText.setFillColor(Color::White);
        livesText.setPosition(420, 30);
        scoreText.setFont(font);
        scoreText.setCharacterSize(45);
        scoreText.setFillColor(Color::Black);
        scoreText.setPosition(135, 27);
        updateScoreText();

        waveManager.startNextWave();
        startWave(waveManager.getCurrentWave());
        gameOverBackground.setSize(Vector2f(1100, 790));
        gameOverBackground.setFillColor(Color(0, 0, 0, 150));

        gameOverText.setFont(font);
        gameOverText.setString("GAME OVER!");
        gameOverText.setCharacterSize(100);
        gameOverText.setFillColor(Color::Red);
        gameOverText.setStyle(Text::Bold);
        gameOverText.setOrigin(
            gameOverText.getLocalBounds().width / 2,
            gameOverText.getLocalBounds().height / 2);
        gameOverText.setPosition(550, 395);
        winBackground.setSize(Vector2f(1100, 790));
        winBackground.setFillColor(Color(0, 0, 0, 150));

        winText.setFont(font);
        winText.setString("YOU WON!");
        winText.setCharacterSize(100);
        winText.setFillColor(Color::White);
        winText.setStyle(Text::Bold);
        winText.setOrigin(
            winText.getLocalBounds().width / 2,
            winText.getLocalBounds().height / 2);
        winText.setPosition(550, 395);
    }

    void Game::playGameMusic()
    {
        gameMusic.play();
    }

    void Game::stopGameMusic()
    {
        gameMusic.stop();
    }

    void Game::updateLivesDisplay()
    {
        livesText.setString(to_string(playerLives));
    }
    void Game::decreaseLife()
    {
        if (playerLives > 0)
        {
            playerLives--;
            updateLivesDisplay();
        }

        if (playerLives <= 0 && !isGameOver)
        {
            isGameOver = true;
        }
    }
    void Game::spawnSingleBalloon(const std::string &type)
    {
        vector<Vector2f> path = extractPath(map.getGrid(), tileSize, offsetX, offsetY);

        if (type == "Normal")
        {
            balloons.emplace_back(balloonTexture, path, 150.0f, tileSize);
        }
        else if (type == "Pregnant")
        {
            pregnantBalloons.emplace_back(pregnantBalloonTexture, path, 150.0f, tileSize);
        }
    }

    void Game::updateBalloons(float deltaTime)
    {
        for (auto it = balloons.begin(); it != balloons.end();)
        {
            it->update(deltaTime);

            if (it->reachedEnd())
            {
                decreaseLife();
                it->markCounted();
                it = balloons.erase(it);
            }
            else
            {
                ++it;
            }
        }
        for (auto it = pregnantBalloons.begin(); it != pregnantBalloons.end();)
        {
            it->update(deltaTime);

            if (it->reachedEnd())
            {
                decreaseLife();
                it->markCounted();
                it = pregnantBalloons.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    void Game::startWave(const AttackWave &wave)
    {
        balloonsToSpawn = wave.enemiesCount;
    }

    bool Game::loadMap(const string &path)
    {
        bool mapLoaded = map.loadFromFile(path);
        int mapRows = map.getGrid().size();
        int mapCols = map.getGrid()[0].size();
        float purpleLeft = 0.0f;
        float purpleTop = 108.0f;
        float purpleWidth = 850.0f;
        float purpleHeight = 680.0f;
        float tileWidth = purpleWidth / static_cast<float>(mapCols);
        float tileHeight = purpleHeight / static_cast<float>(mapRows);

        tileSize = std::floor(std::min(tileWidth, tileHeight));
        float mapPixelWidth = tileSize * mapCols;
        float mapPixelHeight = tileSize * mapRows;
        offsetX = purpleLeft + (purpleWidth - mapPixelWidth) / 2.0f;
        offsetY = purpleTop + (purpleHeight - mapPixelHeight) / 2.0f;
        bombTexture.loadFromFile("assets/weapons/fire.png");
        iceTexture.loadFromFile("assets/weapons/ice.png");
        normalTexture.loadFromFile("assets/weapons/normal.png");

        return mapLoaded;
    }

    bool Game::loadBackground(const string &imagePath)
    {
        if (!backgroundTexture.loadFromFile("assets/background/background.png"))
        {
            cerr << "Failed to load background image!" << endl;
            return false;
        }
        backgroundSprite.setTexture(backgroundTexture);
        return true;
    }

    bool Game::allBalloonsSpawned() const
    {
        for (const auto &pair : balloonsToSpawn)
        {
            if (pair.second > 0)
                return false;
        }
        return true;
    }

     string Game::chooseBalloonType()
    {
        std::vector<std::string> availableTypes;
        for (const auto &pair : balloonsToSpawn)
        {
            if (pair.second > 0)
            {
                availableTypes.push_back(pair.first);
            }
        }

        if (availableTypes.empty())
            return "";
        return availableTypes[rand() % availableTypes.size()];
    }
    void Game::damageBalloonsInRange(const Vector2f &center, float range)
    {
        for (auto it = balloons.begin(); it != balloons.end();)
        {
            Vector2f pos = it->getPosition();
            float dist = sqrt(pow(pos.x - center.x, 2) + pow(pos.y - center.y, 2));

            if (dist <= range)
            {
                it = balloons.erase(it);
                score += 10;
            }
            else
            {
                ++it;
            }
        }

        for (auto it = pregnantBalloons.begin(); it != pregnantBalloons.end();)
        {
            Vector2f pos = it->getPosition();
            float dist = sqrt(pow(pos.x - center.x, 2) + pow(pos.y - center.y, 2));

            if (dist <= range)
            {
                vector<Vector2f> path = extractPath(map.getGrid(), tileSize, offsetX, offsetY);
                int currentPathIndex = it->getCurrentPathIndex();

                it = pregnantBalloons.erase(it);
                score += 20;
                float offsetX = 15.0f;
                Balloon newBalloon1(balloonTexture, path, 150.0f, tileSize);
                newBalloon1.setSpritePosition(Vector2f(
                    pos.x + offsetX,
                    pos.y));
                newBalloon1.setCurrentPathIndex(currentPathIndex);
                balloons.push_back(newBalloon1);

                Balloon newBalloon2(balloonTexture, path, 150.0f, tileSize);
                newBalloon2.setSpritePosition(Vector2f(
                    pos.x - offsetX,
                    pos.y));
                newBalloon2.setCurrentPathIndex(currentPathIndex);
                balloons.push_back(newBalloon2);
            }
            else
            {
                ++it;
            }
        }
        updateScoreText();
    }
    PregnantBalloon *findBestBombTarget(const Vector2f &bombPos, float range, vector<PregnantBalloon> &balloons)
    {
        PregnantBalloon *bestTarget = nullptr;
        int maxNeighbors = -1;

        for (auto &balloon : balloons)
        {
            Vector2f pos = balloon.getPosition();
            float dist = sqrt(pow(pos.x - bombPos.x, 2) + pow(pos.y - bombPos.y, 2));

            if (dist <= range)
            {
                int neighbors = 0;
                for (auto &other : balloons)
                {
                    Vector2f otherPos = other.getPosition();
                    float otherDist = sqrt(pow(otherPos.x - pos.x, 2) + pow(otherPos.y - pos.y, 2));
                    if (otherDist <= range)
                    {
                        neighbors++;
                    }
                }

                if (neighbors > maxNeighbors)
                {
                    maxNeighbors = neighbors;
                    bestTarget = &balloon;
                }
            }
        }

        return bestTarget;
    }

    void Game::update(RenderWindow &window)
    {
        if (isGameOver || isGameWon)
            return;
        float deltaTime = clock.restart().asSeconds();
        updateBalloons(deltaTime);
        waveManager.update(deltaTime);
        timeSinceLastSpawn += deltaTime;

        if (waveManager.waveInProgress())
        {
            spawnBalloons(deltaTime);

            if (allBalloonsSpawned() && balloons.empty() && pregnantBalloons.empty())
            {
                waveManager.endWave();
                if (static_cast<size_t>(waveManager.getCurrentWaveNumber()) <= ATTACKING_PLAN.size())
                {
                    waveManager.startNextWave();
                    if (static_cast<size_t>(waveManager.getCurrentWaveNumber()) <= ATTACKING_PLAN.size())
                    {
                        startWave(waveManager.getCurrentWave());
                    }
                }
            }
        }

        for (auto &bomb : placedBombs)
        {
            bomb.timeSinceLastShot += deltaTime;
            switch (bomb.type)
            {
            case BombMenu::BombType::NORMAL:
            {
                if (bomb.timeSinceLastShot >= bomb.shootCooldown)
                {
                    PregnantBalloon *closestPregnant = nullptr;
                    Balloon *closestNormal = nullptr;
                    float minDist = bomb.rangeCircle.getRadius();
                    Vector2f targetPos;
                    for (auto &pBalloon : pregnantBalloons)
                    {
                        Vector2f pos = pBalloon.getPosition();
                        float dist = sqrt(pow(pos.x - bomb.sprite.getPosition().x, 2) +
                                          pow(pos.y - bomb.sprite.getPosition().y, 2));

                        if (dist <= minDist)
                        {
                            closestPregnant = &pBalloon;
                            minDist = dist;
                            targetPos = pos;
                        }
                    }
                    if (!closestPregnant)
                    {
                        for (auto &balloon : balloons)
                        {
                            Vector2f pos = balloon.getPosition();
                            float dist = sqrt(pow(pos.x - bomb.sprite.getPosition().x, 2) +
                                              pow(pos.y - bomb.sprite.getPosition().y, 2));

                            if (dist <= minDist)
                            {
                                closestNormal = &balloon;
                                minDist = dist;
                                targetPos = pos;
                            }
                        }
                    }
                    if (closestPregnant || closestNormal)
                    {
                        bomb.bullets.emplace_back(bomb.sprite.getPosition(), targetPos, Color(255, 165, 0));
                        bomb.timeSinceLastShot = 0.0f;
                    }
                }
                break;
            }

            case BombMenu::BombType::BOMB:
            {
                bomb.shootCooldown = 3.0f;
                if (bomb.timeSinceLastShot >= bomb.shootCooldown)
                {
                    Balloon *target = findBestBombTarget(bomb.sprite.getPosition(), bomb.rangeCircle.getRadius(), balloons);
                    if (!target)
                    {
                        PregnantBalloon *pTarget = findBestBombTarget(bomb.sprite.getPosition(), bomb.rangeCircle.getRadius(), pregnantBalloons);
                        if (!pTarget)
                            continue;
                        bomb.bullets.emplace_back(bomb.sprite.getPosition(), pTarget->getPosition(), Color::Red);
                        bomb.timeSinceLastShot = 0.0f;
                        continue;
                    }
                    bomb.bullets.emplace_back(bomb.sprite.getPosition(), target->getPosition(), Color::Red);
                    bomb.timeSinceLastShot = 0.0f;
                }
                break;
            }
            case BombMenu::BombType::ICE:
                if (bomb.timeSinceLastShot >= bomb.shootCooldown)
                {
                    PregnantBalloon *closestPregnant = nullptr;
                    Balloon *closestNormal = nullptr;
                    float minDist = bomb.rangeCircle.getRadius();
                    for (auto &balloon : balloons)
                    {
                        Vector2f pos = balloon.getPosition();
                        float dist = sqrt(pow(pos.x - bomb.sprite.getPosition().x, 2) +
                                          pow(pos.y - bomb.sprite.getPosition().y, 2));

                        if (dist <= minDist && balloon.canFreeze())
                        {
                            closestNormal = &balloon;
                            minDist = dist;
                        }
                    }
                    if (!closestNormal)
                    {
                        for (auto &pBalloon : pregnantBalloons)
                        {
                            Vector2f pos = pBalloon.getPosition();
                            float dist = sqrt(pow(pos.x - bomb.sprite.getPosition().x, 2) +
                                              pow(pos.y - bomb.sprite.getPosition().y, 2));

                            if (dist <= minDist && pBalloon.canFreeze())
                            {
                                closestPregnant = &pBalloon;
                                minDist = dist;
                            }
                        }
                    }
                    if (closestNormal || closestPregnant)
                    {
                        Vector2f targetPos = closestNormal ? closestNormal->getPosition() : closestPregnant->getPosition();
                        bomb.bullets.emplace_back(bomb.sprite.getPosition(), targetPos, Color(100, 200, 255));
                        bomb.timeSinceLastShot = 0.0f;
                    }
                }
                break;

            default:
                break;
            }
            for (auto &bullet : bomb.bullets)
            {
                bullet.update(deltaTime);
            }
            bomb.bullets.erase(
                remove_if(bomb.bullets.begin(), bomb.bullets.end(),
                          [&](Bullet &bullet)
                          {
                              if (!bullet.isActive())
                                  return true;

                              bool hit = false;
                              for (auto it = balloons.begin(); it != balloons.end();)
                              {
                                  Vector2f balloonPos = it->getPosition();
                                  Vector2f bulletPos = bullet.getPosition();
                                  float dist = sqrt(pow(balloonPos.x - bulletPos.x, 2) +
                                                    pow(balloonPos.y - bulletPos.y, 2));

                                  if (dist < tileSize / 2.0f)
                                  {
                                      if (bomb.type == BombMenu::BombType::BOMB)
                                      {
                                          damageBalloonsInRange(bulletPos, bomb.damageRange);
                                      }
                                      else if (bomb.type == BombMenu::BombType::ICE)
                                      {
                                          it->freeze();
                                          score += 5;
                                          updateScoreText();
                                      }
                                      else
                                      {
                                          it = balloons.erase(it);
                                          score += 10;
                                          updateScoreText();
                                      }
                                      hit = true;
                                      break;
                                  }
                                  else
                                  {
                                      ++it;
                                  }
                              }
                              if (!hit)
                              {
                                  for (auto it = pregnantBalloons.begin(); it != pregnantBalloons.end();)
                                  {
                                      Vector2f balloonPos = it->getPosition();
                                      Vector2f bulletPos = bullet.getPosition();
                                      float dist = sqrt(pow(balloonPos.x - bulletPos.x, 2) +
                                                        pow(balloonPos.y - bulletPos.y, 2));

                                      if (dist < tileSize / 2.0f)
                                      {
                                          if (bomb.type == BombMenu::BombType::BOMB)
                                          {
                                              damageBalloonsInRange(bulletPos, bomb.damageRange);
                                          }
                                          else if (bomb.type == BombMenu::BombType::ICE)
                                          {
                                              it->freeze();
                                          }
                                          else
                                          {
                                              vector<Vector2f> path = extractPath(map.getGrid(), tileSize, offsetX, offsetY);
                                              Vector2f splitPos = it->getPosition();
                                              int currentPathIndex = it->getCurrentPathIndex();

                                              it = pregnantBalloons.erase(it);
                                              score += 20;

                                              for (int i = 0; i < 2; i++)
                                              {
                                                  float offsetX = (i == 0) ? -20.0f : 20.0f;
                                                  float offsetY = (i == 0) ? -0.0f : 0.0f;

                                                  Balloon newBalloon(
                                                      balloonTexture, path, 150.0f, tileSize,
                                                      offsetX, offsetY);

                                                  newBalloon.setSpritePosition(Vector2f(
                                                      splitPos.x + offsetX,
                                                      splitPos.y + offsetY));
                                                  newBalloon.setCurrentPathIndex(currentPathIndex);
                                                  balloons.push_back(newBalloon);
                                              }
                                          }
                                          hit = true;
                                          break;
                                      }
                                      else
                                      {
                                          ++it;
                                      }
                                  }
                              }

                              return hit;
                          }),
                bomb.bullets.end());
        }
        bombMenu.handleMouseEvents(window, score);
        if (Mouse::isButtonPressed(Mouse::Left))
        {
            Vector2i mousePos = Mouse::getPosition(window);
            Vector2f worldPos = window.mapPixelToCoords(mousePos);

            BombMenu::BombType selected = bombMenu.getSelectedBomb();

            if (selected != BombMenu::BombType::NONE)
            {
                int tileX = static_cast<int>((worldPos.x - offsetX) / tileSize);
                int tileY = static_cast<int>((worldPos.y - offsetY) / tileSize);
                const auto &grid = map.getGrid();

                if (tileY >= 0 && tileY < grid.size() &&
                    tileX >= 0 && tileX < grid[tileY].size())
                {
                    char tileChar = grid[tileY][tileX];
                    if (tileChar == '-')
                    {
                        bool alreadyPlaced = false;
                        for (const auto &bomb : placedBombs)
                        {
                            if (bomb.tilePos == Vector2i(tileX, tileY))
                            {
                                alreadyPlaced = true;
                                break;
                            }
                        }

                        if (!alreadyPlaced)
                        {
                            int cost = bombMenu.getBombCost(selected);
                            if (score >= cost)
                            {
                                placeBomb(tileX, tileY, selected);
                                score -= cost;
                                updateScoreText();
                                bombMenu.resetSelection();
                            }
                        }
                    }
                }
            }
        }
        if (waveManager.getCurrentWaveNumber() >= ATTACKING_PLAN.size() &&
            playerLives > 0 &&
            balloons.empty() &&
            pregnantBalloons.empty())
        {
            isGameWon = true;
        }
    }
    void Game::placeBomb(int x, int y, BombMenu::BombType selectedBomb)
    {
        Texture *selectedTexture = nullptr;
        switch (selectedBomb)
        {
        case BombMenu::BombType::BOMB:
            selectedTexture = &bombTexture;
            break;
        case BombMenu::BombType::ICE:
            selectedTexture = &iceTexture;
            break;
        case BombMenu::BombType::NORMAL:
            selectedTexture = &normalTexture;
            break;
        default:
            return;
        }

        if (selectedTexture)
        {
            Sprite bombSprite;
            bombSprite.setTexture(*selectedTexture);
            Vector2u textureSize = selectedTexture->getSize();
            bombSprite.setOrigin(textureSize.x / 2.0f, textureSize.y / 2.0f);
            float scaleX = tileSize / static_cast<float>(textureSize.x);
            float scaleY = tileSize / static_cast<float>(textureSize.y);
            bombSprite.setScale(scaleX, scaleY);
            float posX = offsetX + x * tileSize + tileSize / 2.0f;
            float posY = offsetY + y * tileSize + tileSize / 2.0f;
            bombSprite.setPosition(posX, posY);

            CircleShape rangeCircle;
            rangeCircle.setRadius(tileSize * 1.5f);
            rangeCircle.setOrigin(rangeCircle.getRadius(), rangeCircle.getRadius());
            rangeCircle.setFillColor(Color(255, 255, 255, 64));
            rangeCircle.setPosition(posX, posY);
            PlacedBomb newBomb;
            newBomb.type = selectedBomb;
            newBomb.tilePos = Vector2i(x, y);
            newBomb.sprite = bombSprite;
            newBomb.rangeCircle = rangeCircle;
            newBomb.damageRange = 1.0f * tileSize;

            placedBombs.push_back(newBomb);
        }
    }

    void Game::render(RenderWindow &window)
    {
        window.clear();
        window.draw(backgroundSprite);
        window.draw(heartSprite);
        window.draw(livesText);
        map.draw(window, tileSize, offsetX, offsetY);
        for (auto &balloon : balloons)
        {
            balloon.draw(window);
        }
        for (auto &pBalloon : pregnantBalloons)
        {
            pBalloon.draw(window);
        }
        for (const auto &bomb : placedBombs)
        {
            window.draw(bomb.sprite);
            window.draw(bomb.rangeCircle);
        }

        for (const auto &bomb : placedBombs)
        {
            for (const auto &bullet : bomb.bullets)
            {
                bullet.draw(window);
            }
        }
        for (auto &balloon : balloons)
        {
            balloon.draw(window);
        }

        bombMenu.draw(window, score);
        window.draw(titleText);
        window.draw(scoreText);

        sf::Text waveText;
        waveText.setFont(font);
        waveText.setString(std::to_string(waveManager.getCurrentWaveNumber()));
        waveText.setPosition(960, 20);
        waveText.setCharacterSize(60);
        waveText.setFillColor(sf::Color::White);
        window.draw(waveText);
        if (isGameWon)
        {
            window.draw(winBackground);
            window.draw(winText);
        }
        else if (isGameOver)
        {
            window.draw(gameOverBackground);
            window.draw(gameOverText);
        }

        window.display();
    }

    void Game::spawnBalloons(float deltaTime)
    {
        static float timeSinceLastSpawn = 0;
        static float minSpawnGap = 0.5f;
        timeSinceLastSpawn += deltaTime;

        if (!waveManager.waveInProgress() || allBalloonsSpawned())
            return;

        const AttackWave &currentWave = waveManager.getCurrentWave();
        auto gap = currentWave.enemyLaunchGapMs;
        float randomGap = static_cast<float>(gap.first + rand() % (gap.second - gap.first)) / 1000.0f;
        randomGap = max(randomGap, minSpawnGap);

        if (timeSinceLastSpawn >= randomGap)
        {
            std::string type = chooseBalloonType();
            if (!type.empty())
            {
                spawnSingleBalloon(type);
                balloonsToSpawn[type]--;
                timeSinceLastSpawn = 0;
            }
        }
    }

    Balloon* Game::findBestBombTarget(const sf::Vector2f& bombPos, float range, 
        std::vector<Balloon>& balloons) {
Balloon* bestTarget = nullptr;
int maxNeighbors = -1;

for (auto& balloon : balloons) {
sf::Vector2f pos = balloon.getPosition();
float dist = sqrt(pow(pos.x - bombPos.x, 2) + pow(pos.y - bombPos.y, 2));

if (dist <= range) {
int neighbors = 0;
for (auto& other : balloons) {
sf::Vector2f otherPos = other.getPosition();
float otherDist = sqrt(pow(otherPos.x - pos.x, 2) + pow(otherPos.y - pos.y, 2));
if (otherDist <= range) {
neighbors++;
}
}

if (neighbors > maxNeighbors) {
maxNeighbors = neighbors;
bestTarget = &balloon;
}
}
}

return bestTarget;
}

PregnantBalloon* Game::findBestBombTarget(const sf::Vector2f& bombPos, float range,
                std::vector<PregnantBalloon>& balloons) {
PregnantBalloon* bestTarget = nullptr;
int maxNeighbors = -1;

for (auto& balloon : balloons) {
sf::Vector2f pos = balloon.getPosition();
float dist = sqrt(pow(pos.x - bombPos.x, 2) + pow(pos.y - bombPos.y, 2));

if (dist <= range) {
int neighbors = 0;
for (auto& other : balloons) {
sf::Vector2f otherPos = other.getPosition();
float otherDist = sqrt(pow(otherPos.x - pos.x, 2) + pow(otherPos.y - pos.y, 2));
if (otherDist <= range) {
neighbors++;
}
}

if (neighbors > maxNeighbors) {
maxNeighbors = neighbors;
bestTarget = &balloon;
}
}
}

return bestTarget;
}
