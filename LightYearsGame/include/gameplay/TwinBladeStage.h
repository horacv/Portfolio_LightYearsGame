#ifndef LY_TWIN_BLADE_STAGE_H
#define LY_TWIN_BLADE_STAGE_H

#include "gameplay/GameStage.h"

#include <SFML/Graphics.hpp>
#include "framework/TimerManager.h"

namespace ly
{
    /**/
	class TwinBladeStage final : public GameStage
	{
	public:
		explicit TwinBladeStage(World* world, const sol::table& configData = sol::lua_nil);

	private:
		float mSpawnInterval;
		float mSpawnDistanceToCenter;

		sf::Vector2f mLeftSpawnLocation;
		sf::Vector2f mRightSpawnLocation;
		sf::Vector2f mSpawnLocation;

		TimerHandle mSpawnTimer;

		int mMaxSpawnAmount;
		int mCurrentSpawnCount;

	    int mEnemiesDestroyed;

	    void StartStage() override;
		void EndStage() override;
		void SpawnTwinBlade();

	    void OnEnemyDestroyed(Object* Enemy) override;
	};
}

#endif
