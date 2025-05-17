#include "WaveManager.h"

const std::vector<AttackWave> ATTACKING_PLAN = {
    {{{"Normal", 5}}, {500, 700}},
    {{{"Normal", 10}, {"Pregnant", 5}}, {400, 600}},
    {{{"Normal", 15}, {"Pregnant", 10}}, {200, 400}}
};

const int WAVE_LAUNCH_GAP_SECS = 10;

WaveManager::WaveManager() : currentWaveIndex(0), timeSinceLastWave(0),
                            isWaveActive(false), allEnemiesDefeated(false),
                            waveCooldown(WAVE_LAUNCH_GAP_SECS)
{
    waves = ATTACKING_PLAN;
}

void WaveManager::signalEnemiesDefeated()
{
    allEnemiesDefeated = true;
}

void WaveManager::startNextWave()
{
    if (currentWaveIndex < waves.size())
    {
        isWaveActive = true;
        allEnemiesDefeated = false;
        currentWaveIndex++;
    }
}

const AttackWave& WaveManager::getCurrentWave() const
{
    return waves[currentWaveIndex - 1];
}

bool WaveManager::waveInProgress() const { return isWaveActive; }
int WaveManager::getCurrentWaveNumber() const { return currentWaveIndex; }

void WaveManager::endWave()
{
    isWaveActive = false;
    timeSinceLastWave = 0.0f;
}

void WaveManager::update(float deltaTime)
{
    if (!isWaveActive && currentWaveIndex < waves.size())
    {
        timeSinceLastWave += deltaTime;
        if (timeSinceLastWave >= waveCooldown)
        {
            startNextWave();
            timeSinceLastWave = 0;
        }
    }
}
