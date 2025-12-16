#include "gameplay/ChaosStage.h"

#include "enemy/Hexagon.h"
#include "enemy/TwinBlade.h"
#include "enemy/UFO.h"
#include "enemy/Vanguard.h"
#include "framework/MathUtility.h"
#include "framework/World.h"

namespace ly
{
    ChaosStage::ChaosStage(World* world, const sol::table& configData)
    : GameStage(world, configData)
    , bSpawningTimerExpired(false)
    {
        if (!configData.valid())
            return;

        mMinSpawnInterval = configData["spawn_interval_min"].get_or<float>(1);
        mMaxSpawnInterval = configData["spawn_interval_max"].get_or<float>(4);
        mSpawnIntervalDecrement = configData["spawn_interval_decrement_value"].get_or<float>(0.5);
        mSpawnDecrementInterval = configData["spawn_interval_decrement_interval"].get_or<float>(5);
        mStageDuration = configData["stage_duration"].get_or<float>(5);
    }

    void ChaosStage::IncreaseDifficulty()
    {
        mMaxSpawnInterval = std::clamp(mMaxSpawnInterval - mSpawnIntervalDecrement, mMinSpawnInterval, mMaxSpawnInterval);
    }

    void ChaosStage::StageDurationExpired()
    {
        bSpawningTimerExpired = true;

        TimerManager::Get().ClearTimer(mSpawnTimer);
        TimerManager::Get().ClearTimer(mChangeSpawnIntervalTimer);
    }

    sf::Vector2f ChaosStage::GetRandomSpawnLocationTop() const
    {
        const sf::Vector2u windowSize = GetWorld()->GetWindowSize();
        const float spawnLocationX = RandomInRange(0.f, static_cast<float>(windowSize.x) - 100.f);
        constexpr float spawnLocationY = -100.f;

        return {spawnLocationX, spawnLocationY};
    }

    sf::Vector2f ChaosStage::GetRandomSpawnLocationSides() const
    {
        const sf::Vector2u windowSize = GetWorld()->GetWindowSize();
        float spawnLocationX = 0;
        const float spawnLocationY = RandomInRange(0.f, static_cast<float>(windowSize.y));

        if (RandomInRange(-1.f, 1.f) < 0)
        {
            spawnLocationX = static_cast<float>(windowSize.x) + 100.f;
        }
        else
        {
            spawnLocationX = -100.f;
        }

        return {spawnLocationX, spawnLocationY};
    }

    void ChaosStage::StartStage()
    {
        TimerManager::Get().SetTimer(GetWeakPtr(), &ChaosStage::IncreaseDifficulty,
            mChangeSpawnIntervalTimer, mSpawnDecrementInterval, true, GetInitialSpawnDelay());

        TimerManager::Get().SetTimer(GetWeakPtr(), &ChaosStage::SpawnVanguard,
            mInitialSpawnTimer, GetInitialSpawnDelay(), false);

        TimerManager::Get().SetTimer(GetWeakPtr(), &ChaosStage::StageDurationExpired,
            mStageDurationExpiredTimer, mStageDuration);

        GameStage::StartStage();
    }

    void ChaosStage::SpawnVanguard()
    {
        if (World* World = GetWorld())
        {
            const sol::state& luaState = World->GetApplication()->GetLuaState();
            const auto newVanguard = World->SpawnActor<Vanguard>(luaState["current_level"]["enemies"]["vanguard"]);
            newVanguard.lock()->SetActorLocation(GetRandomSpawnLocationTop());
            newVanguard.lock()->onDestroy.BindEvent(GetWeakPtr(), &ChaosStage::OnEnemyDestroyed);
            mSpawnedEnemyIDs.emplace(newVanguard.lock()->GetUniqueID());
            TimerManager::Get().SetTimer(GetWeakPtr(), &ChaosStage::SpawnTwinBlade, mSpawnTimer, mMaxSpawnInterval);
        }
    }

    void ChaosStage::SpawnTwinBlade()
    {
        if (World* World = GetWorld())
        {
            const sol::state& luaState = World->GetApplication()->GetLuaState();
            const auto newTwinBlade = World->SpawnActor<TwinBlade>(luaState["current_level"]["enemies"]["twin_blade"]);
            newTwinBlade.lock()->SetActorLocation(GetRandomSpawnLocationTop());
            newTwinBlade.lock()->onDestroy.BindEvent(GetWeakPtr(), &ChaosStage::OnEnemyDestroyed);
            mSpawnedEnemyIDs.emplace(newTwinBlade.lock()->GetUniqueID());
            TimerManager::Get().SetTimer(GetWeakPtr(), &ChaosStage::SpawnHexagon, mSpawnTimer, mMaxSpawnInterval);
        }
    }

    void ChaosStage::SpawnHexagon()
    {
        if (World* World = GetWorld())
        {
            const sol::state& luaState = World->GetApplication()->GetLuaState();
            const auto newHexagon = World->SpawnActor<Hexagon>(luaState["current_level"]["enemies"]["hexagon"]);
            newHexagon.lock()->SetActorLocation(GetRandomSpawnLocationTop());
            newHexagon.lock()->onDestroy.BindEvent(GetWeakPtr(), &ChaosStage::OnEnemyDestroyed);
            mSpawnedEnemyIDs.emplace(newHexagon.lock()->GetUniqueID());
            TimerManager::Get().SetTimer(GetWeakPtr(), &ChaosStage::SpawnUFO, mSpawnTimer, mMaxSpawnInterval);
        }
    }

    void ChaosStage::SpawnUFO()
    {
        if (World* World = GetWorld())
        {
            const sol::state& luaState = World->GetApplication()->GetLuaState();
            const auto newUFO = World->SpawnActor<UFO>(luaState["current_level"]["enemies"]["ufo"]);

            const sf::Vector2f spawnLocation = GetRandomSpawnLocationSides();
            const auto windowCenter = sf::Vector2f(static_cast<float>(World->GetWindowSize().x) * 0.5f, static_cast<float>(World->GetWindowSize().y) * 0.5f);
            sf::Vector2f directionToCenter = windowCenter - spawnLocation;
            NormalizeVector2(directionToCenter);

            newUFO.lock()->SetActorLocation(spawnLocation);
            newUFO.lock()->SetVelocity(directionToCenter * 200.f);
            newUFO.lock()->onDestroy.BindEvent(GetWeakPtr(), &ChaosStage::OnEnemyDestroyed);

            mSpawnedEnemyIDs.emplace(newUFO.lock()->GetUniqueID());

            TimerManager::Get().SetTimer(GetWeakPtr(), &ChaosStage::SpawnVanguard, mSpawnTimer, mMaxSpawnInterval);
        }
    }

    void ChaosStage::EndStage()
    {
        GameStage::EndStage();
    }

    void ChaosStage::OnEnemyDestroyed(Object* Enemy)
    {
        GameStage::OnEnemyDestroyed(Enemy);

        mSpawnedEnemyIDs.erase(Enemy->GetUniqueID());

        if (bSpawningTimerExpired && mSpawnedEnemyIDs.empty() && !IsFinished())
        {
            EndStage();
        }
    }
}
