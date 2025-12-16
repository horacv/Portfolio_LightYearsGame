#include "gameplay/VanguardStage.h"

#include "enemy/Vanguard.h"
#include "framework/World.h"

namespace ly
{
	VanguardStage::VanguardStage(World* world, const sol::table& configData)
	: GameStage(world, configData)
	, mRowSpawnCount(0)
	, mCurrentRowVanguardCount(0)
	{
	    if (!configData.valid())
	        return;

	    mSpawnInterval = configData["spawn_interval"].get_or<float>(1.5);
	    mSwitchInterval = configData["row_switch_interval"].get_or<float>(5.0);
	    mSpawnDistanceToBorder = configData["spawn_padding_to_window_border_x"].get_or<float>(100.0);
        mRowsToSpawn = configData["rows_to_spawn"].get_or(2);
	    mEnemiesPerRow = configData["enemies_per_row"].get_or(5);
	}

	void VanguardStage::StartStage()
	{
	    constexpr float spawnLocationY = -100.f;
		const sf::Vector2u windowSize = GetWorld()->GetWindowSize();
		mLeftSpawnLocation = sf::Vector2f(mSpawnDistanceToBorder, spawnLocationY);
		mRightSpawnLocation = sf::Vector2f(static_cast<float>(windowSize.x) - mSpawnDistanceToBorder, spawnLocationY);

		TimerManager::Get().SetTimer(GetWeakPtr(), &VanguardStage::SwitchRow,
		    mSpawnTimer , mSpawnInterval, false, GetInitialSpawnDelay());

	    GameStage::StartStage();
	}

	void VanguardStage::EndStage()
	{
	    TimerManager::Get().ClearTimer(mSpawnTimer);
	    TimerManager::Get().ClearTimer(mSwitchTimer);

		GameStage::EndStage();
	}

	void VanguardStage::SpawnVanguard()
	{
	    World* world = GetWorld();
	    const sol::state& luaState = world->GetApplication()->GetLuaState();
		const auto newVanguard = world->SpawnActor<Vanguard>(luaState["current_level"]["enemies"]["vanguard"]);
		newVanguard.lock()->SetActorLocation(mSpawnLocation);
	    newVanguard.lock()->onDestroy.BindEvent(GetWeakPtr(), &VanguardStage::OnEnemyDestroyed);
		++mCurrentRowVanguardCount;

		if (mCurrentRowVanguardCount == mEnemiesPerRow)
		{
			TimerManager::Get().ClearTimer(mSpawnTimer);
			TimerManager::Get().SetTimer(GetWeakPtr(), &VanguardStage::SwitchRow, mSwitchTimer , mSwitchInterval, false);
			mCurrentRowVanguardCount = 0;
		}
	}

	void VanguardStage::SwitchRow()
    {
        if (mRowSpawnCount == mRowsToSpawn)
        {
            return;
        }

        if (mSpawnLocation == mLeftSpawnLocation)
        {
            mSpawnLocation = mRightSpawnLocation;
        }
        else
        {
            mSpawnLocation = mLeftSpawnLocation;
        }

        TimerManager::Get().SetTimer(GetWeakPtr(), &VanguardStage::SpawnVanguard, mSpawnTimer, mSpawnInterval, true);
        mRowSpawnCount++;
    }

    void VanguardStage::OnEnemyDestroyed(Object* Enemy)
    {
	    GameStage::OnEnemyDestroyed(Enemy);

	    if (GetEnemiesDestroyedCount() >= mRowsToSpawn * mEnemiesPerRow && !IsFinished())
	    {
	        EndStage();
	    }
    }
}
