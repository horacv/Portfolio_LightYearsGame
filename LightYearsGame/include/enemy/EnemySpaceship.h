#ifndef LY_ENEMY_SPACESHIP_H
#define LY_ENEMY_SPACESHIP_H

#include "spaceship/Spaceship.h"

#include "player/Reward.h"

namespace ly
{
	class EnemySpaceship : public Spaceship
	{
	public:
		explicit EnemySpaceship(World* owningWorld, const sol::table& config = sol::lua_nil);

		void SetScoreAmount(const unsigned int scoreAmount) { mScoreAmount = scoreAmount; }

		// Normalized value between 0 and 1
		void SetRewardSpawnWeight(float rewardSpawnWeight);
		void Tick(float deltaTime) override;

	private:
		float mCollisionDamage;
		unsigned int mScoreAmount;
		float mRewardSpawnWeight;

		List<RewardFactoryFunction> mRewards;

		void OnActorBeginOverlap(Actor* other) override;
		void OnActorEndOverlap(Actor* other) override;
		void OnDefeated() override;
		void SpawnReward() const;
	};
}
#endif
