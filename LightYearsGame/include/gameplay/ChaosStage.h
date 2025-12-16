#ifndef LY_CHAOS_STAGE_H
#define LY_CHAOS_STAGE_H

#include "gameplay/GameStage.h"

#include "framework/TimerManager.h"
#include "SFML/Graphics.hpp"

namespace ly
{
    /**/
    class ChaosStage final : public GameStage
    {
    public:
        explicit ChaosStage(World* world, const sol::table& configData = sol::lua_nil);

    private:
        float mMaxSpawnInterval;
        float mMinSpawnInterval;

        float mSpawnIntervalDecrement;
        float mSpawnDecrementInterval;

        float mStageDuration;
        bool bSpawningTimerExpired;

        Set<unsigned int> mSpawnedEnemyIDs;

        TimerHandle mInitialSpawnTimer;
        TimerHandle mSpawnTimer;
        TimerHandle mChangeSpawnIntervalTimer;
        TimerHandle mStageDurationExpiredTimer;

        void IncreaseDifficulty();
        void StageDurationExpired();

        sf::Vector2f GetRandomSpawnLocationTop() const;
        sf::Vector2f GetRandomSpawnLocationSides() const;

        void StartStage() override;
        void SpawnVanguard();
        void SpawnTwinBlade();
        void SpawnHexagon();
        void SpawnUFO();
        void EndStage() override;

        void OnEnemyDestroyed(Object* Enemy) override;
    };
}

#endif
