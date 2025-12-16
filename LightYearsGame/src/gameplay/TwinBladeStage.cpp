#include "gameplay/TwinBladeStage.h"

#include "enemy/TwinBlade.h"
#include "framework/World.h"

namespace ly
{
    TwinBladeStage::TwinBladeStage(World* world, const sol::table& configData)
    : GameStage(world, configData)
    , mCurrentSpawnCount(0)
    , mEnemiesDestroyed(0)
    {
        if (!configData.valid())
            return;

        mSpawnInterval = configData["spawn_interval"].get_or<float>(1.5);
        mSpawnDistanceToCenter = configData["spawn_offset_from_center"].get_or<float>(100.0);
        mMaxSpawnAmount = configData["max_enemies_to_spawn"].get_or(10);

        mLeftSpawnLocation = sf::Vector2f(static_cast<float>(GetWorld()->GetWindowSize().x) * 0.5f - mSpawnDistanceToCenter, -100.f);
        mRightSpawnLocation = sf::Vector2f(static_cast<float>(GetWorld()->GetWindowSize().x) * 0.5f + mSpawnDistanceToCenter, -100.f);

        mSpawnLocation = mLeftSpawnLocation;
    }

    void TwinBladeStage::StartStage()
    {
        TimerManager::Get().SetTimer(GetWeakPtr(), &TwinBladeStage::SpawnTwinBlade,
            mSpawnTimer, mSpawnInterval, true, GetInitialSpawnDelay());

        GameStage::StartStage();
    }

    void TwinBladeStage::EndStage()
    {
        TimerManager::Get().ClearTimer(mSpawnTimer);
        mCurrentSpawnCount = 0;

        GameStage::EndStage();
    }

    void TwinBladeStage::SpawnTwinBlade()
    {
        if (mCurrentSpawnCount == mMaxSpawnAmount)
        {
            return;
        }

        World* world = GetWorld();
        const sol::state& luaState = world->GetApplication()->GetLuaState();
        const auto newTwinBlade = world->SpawnActor<TwinBlade>(luaState["current_level"]["enemies"]["twin_blade"]);
        newTwinBlade.lock()->SetActorLocation(mSpawnLocation);
        newTwinBlade.lock()->onDestroy.BindEvent(GetWeakPtr(), &TwinBladeStage::OnEnemyDestroyed);

        if (mSpawnLocation == mLeftSpawnLocation)
        {
            mSpawnLocation = mRightSpawnLocation;
        }
        else
        {
            mSpawnLocation = mLeftSpawnLocation;
        }

        ++mCurrentSpawnCount;
    }

    void TwinBladeStage::OnEnemyDestroyed(Object *Enemy)
    {
        GameStage::OnEnemyDestroyed(Enemy);

        if (GetEnemiesDestroyedCount() >= mMaxSpawnAmount && !IsFinished())
        {
            EndStage();
        }
    }
}
