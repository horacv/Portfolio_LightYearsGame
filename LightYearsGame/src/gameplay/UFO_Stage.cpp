#include "gameplay/UFO_Stage.h"

#include "enemy/UFO.h"
#include "framework/MathUtility.h"
#include "framework/TimerManager.h"
#include "framework/World.h"

namespace ly
{
    UFO_Stage::UFO_Stage(World* world, const sol::table& configData)
    : GameStage(world,  configData)
    , mCurrentSpawnCount(0)
    {
        if (!configData.valid())
            return;

        mSpawnInterval = configData["spawn_interval"].get_or<float>(4.0);
        mMaxSpawnAmount = configData["max_enemies_to_spawn"].get_or(10);
        mUFO_Speed = configData["enemy_speed"].get_or<float>(200.0);
    }

    sf::Vector2f UFO_Stage::GetRandomSpawnLocation() const
    {
        const sf::Vector2u windowSize = GetWorld()->GetWindowSize();

        const bool bSpawnRight = RandomInRange(-1.f, 1.f) < 0;
        constexpr float spawnLocationLeftX = -100.f;
        const float spawnLocationRightX = static_cast<float>(windowSize.x) + 100.f;
        const float spawnLocationY = RandomInRange(0.f, static_cast<float>(windowSize.y));

        float spawnLocationX = bSpawnRight ? spawnLocationRightX : spawnLocationLeftX;
        return {spawnLocationX, spawnLocationY};
    }

    void UFO_Stage::SpawnUFO()
    {
        if (mCurrentSpawnCount >= mMaxSpawnAmount)
        {
            return;
        }

        const sf::Vector2u windowSize = GetWorld()->GetWindowSize();
        const auto windowCenter = sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f,
            static_cast<float>(windowSize.y) * 0.5f);
        const sf::Vector2f spawnLocation = GetRandomSpawnLocation();
        sf::Vector2f directionToCenter = windowCenter - spawnLocation;
        NormalizeVector2(directionToCenter);

        const sf::Vector2f spawnVelocity = directionToCenter * mUFO_Speed;

        World* world = GetWorld();
        const sol::state& luaState = world->GetApplication()->GetLuaState();
        const Weak<UFO> newUFO = world->SpawnActor<UFO>(luaState["current_level"]["enemies"]["ufo"]);
        newUFO.lock()->SetActorLocation(spawnLocation);
        newUFO.lock()->SetVelocity(spawnVelocity);

        newUFO.lock()->onDestroy.BindEvent(GetWeakPtr(), &UFO_Stage::OnEnemyDestroyed);

        ++mCurrentSpawnCount;
    }

    void UFO_Stage::StartStage()
    {
        TimerManager::Get().SetTimer(GetWeakPtr(), &UFO_Stage::SpawnUFO,
            mTimer, mSpawnInterval, true, GetInitialSpawnDelay());

        GameStage::StartStage();
    }

    void UFO_Stage::EndStage()
    {
        GameStage::EndStage();

        TimerManager::Get().ClearTimer(mTimer);
    }

    void UFO_Stage::OnEnemyDestroyed(Object *Enemy)
    {
        GameStage::OnEnemyDestroyed(Enemy);

        if (GetEnemiesDestroyedCount() >= mMaxSpawnAmount && !IsFinished())
        {
            EndStage();
        }
    }
}