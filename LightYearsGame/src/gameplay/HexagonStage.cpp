#include "gameplay/HexagonStage.h"

#include "enemy/Hexagon.h"
#include "framework/World.h"

namespace ly
{
    HexagonStage::HexagonStage(World* world, const sol::table& configData)
    : GameStage(world, configData)
    , mSpawnGroupCount(0)
    , mEnemiesPerGroup(0)
    {
        if (!configData.valid())
            return;

        mSpawnInterval = configData["spawn_interval"].get_or<float>(4.0);
        mSideSpawnOffset = configData["side_enemies_spawn_offset_from_center"].get_or<float>(80.0);
        mSpawnGroupAmount = configData["groups_to_spawn"].get_or(5);
        const float enemyCenterOffsetY = configData["center_enemy_offset_y"].get_or<float>(-50.0);

        mCenterSpawnLocation = sf::Vector2f(static_cast<float>(world->GetWindowSize().x) * 0.5f, enemyCenterOffsetY);
        mLeftSpawnLocation = sf::Vector2f(mCenterSpawnLocation.x - mSideSpawnOffset, mCenterSpawnLocation.y - mSideSpawnOffset);
        mRightSpawnLocation = sf::Vector2f(mCenterSpawnLocation.x + mSideSpawnOffset, mCenterSpawnLocation.y - mSideSpawnOffset);
    }

    void HexagonStage::StartStage()
    {
        TimerManager::Get().SetTimer(GetWeakPtr(), &HexagonStage::SpawnHexagon,
            mSpawnTimer, mSpawnInterval, true);

        GameStage::StartStage();
    }

    void HexagonStage::SpawnHexagon()
    {
        if (mSpawnGroupCount >= mSpawnGroupAmount)
        {
            return;
        }

        // The List template type needs to be defined for the MacOS compiler
        const List<sf::Vector2f> spawLocations = {mCenterSpawnLocation, mLeftSpawnLocation, mRightSpawnLocation};
        mEnemiesPerGroup = spawLocations.size();
        for (auto& spawnLocation : spawLocations)
        {
            World* world = GetWorld();
            const sol::state& luaState = world->GetApplication()->GetLuaState();
            Weak<Hexagon> newHexagon = world->SpawnActor<Hexagon>(luaState["current_level"]["enemies"]["hexagon"]);
            newHexagon.lock()->SetActorLocation(spawnLocation);
            newHexagon.lock()->onDestroy.BindEvent(GetWeakPtr(), &HexagonStage::OnEnemyDestroyed);
        }

        ++mSpawnGroupCount;
    }
    void HexagonStage::EndStage()
    {
        GameStage::EndStage();
    }

    void HexagonStage::OnEnemyDestroyed(Object *Enemy)
    {
        GameStage::OnEnemyDestroyed(Enemy);

        if (GetEnemiesDestroyedCount() >= mEnemiesPerGroup * mSpawnGroupAmount && !IsFinished())
        {
            EndStage();
        }
    }
}
