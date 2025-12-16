#ifndef LY_VANGUARD_STAGE_H
#define LY_VANGUARD_STAGE_H

#include "gameplay/GameStage.h"

#include <SFML/Graphics.hpp>
#include "framework/TimerManager.h"

namespace ly
{
    /**/
	class VanguardStage final : public GameStage
	{
	public:
		explicit VanguardStage(World* world, const sol::table& configData = sol::lua_nil);

		void StartStage() override;

	private:
		float mSpawnInterval;
		float mSwitchInterval;
		float mSpawnDistanceToBorder;

		sf::Vector2f mLeftSpawnLocation;
		sf::Vector2f mRightSpawnLocation;
		sf::Vector2f mSpawnLocation;

	    TimerHandle mInitialSpawnTimer;
		TimerHandle mSpawnTimer;
		TimerHandle mSwitchTimer;

		int mRowsToSpawn;
		int mRowSpawnCount;

		int mEnemiesPerRow;
		int mCurrentRowVanguardCount;

		void EndStage() override;
		void SpawnVanguard();
		void SwitchRow();

	    void OnEnemyDestroyed(Object* Enemy) override;

	};
}

#endif
