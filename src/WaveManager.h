#pragma once
#include <vector>
#include <map>
#include <string>
#include <utility>
#include <SFML/System.hpp>


struct AttackWave {
    std::map<std::string, int> enemiesCount;
    std::pair<int, int> enemyLaunchGapMs;
};

extern const std::vector<AttackWave> ATTACKING_PLAN;
extern const int WAVE_LAUNCH_GAP_SECS;

class WaveManager
{
private:
    std::vector<AttackWave> waves;
    int currentWaveIndex;
    float timeSinceLastWave;
    float waveCooldown;
    bool isWaveActive;
    sf::Clock waveClock;
    bool allEnemiesDefeated;

public:
    WaveManager();
    void signalEnemiesDefeated();
    void startNextWave();
    const AttackWave& getCurrentWave() const;
    bool waveInProgress() const;
    int getCurrentWaveNumber() const;
    void endWave();
    void update(float deltaTime);
};
