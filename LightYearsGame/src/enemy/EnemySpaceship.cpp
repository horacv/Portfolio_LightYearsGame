#include "enemy/EnemySpaceship.h"

#include "framework/MathUtility.h"
#include "player/Player.h"
#include "player/PlayerManager.h"

namespace ly
{
	EnemySpaceship::EnemySpaceship(World* owningWorld, const sol::table& config)
	: Spaceship(owningWorld, config)
	, mCollisionDamage(config["collision_damage"].get_or<float>(200.0))
	, mScoreAmount(config["on_destroy_score"].get_or(10))
	, mRewardSpawnWeight(config["reward_spawn_weight"].get_or<float>(0.5))
	{
	    const RewardFactories& rewardFactories = GetAvailableRewardFactories();
	    for (const auto& reward: config["rewards"].get_or<sol::table>(sol::lua_nil))
	    {
	        if (auto it = rewardFactories.find(reward.second.as<std::string>()); it != rewardFactories.end())
	        {
	            mRewards.emplace_back(it->second);
	        }
	    }
		SetTeamID(config["team_id"].get_or(0));
	}

	void EnemySpaceship::SetRewardSpawnWeight(const float rewardSpawnWeight)
	{
		mRewardSpawnWeight = std::clamp(rewardSpawnWeight, 0.f, 1.f);
	}

	void EnemySpaceship::Tick(const float deltaTime)
	{
		Spaceship::Tick(deltaTime);

		if (IsActorOutOfWindowBounds(GetActorGlobalBounds().width * 2.f))
		{
			Destroy();
		}
	}

	void EnemySpaceship::OnActorBeginOverlap(Actor* other)
	{
		Spaceship::OnActorBeginOverlap(other);

		if (IsHostile(other))
		{
			other->ApplyDamage(mCollisionDamage);
		}
	}

	void EnemySpaceship::OnActorEndOverlap(Actor* other)
	{
		Spaceship::OnActorEndOverlap(other);

	}

	void EnemySpaceship::OnDefeated()
	{
		SpawnReward();

		Player* player;
		if (PlayerManager::Get().GetPlayer(player))
		{
			player->AddScore(mScoreAmount);
		}

		Spaceship::OnDefeated();
	}

	void EnemySpaceship::SpawnReward() const
	{
		if (mRewards.empty() || mRewardSpawnWeight <= 0.f)
		{
			return;
		}

		// To not always spawn a reward
		if (mRewardSpawnWeight < RandomInRange(0.f, 1.f))
		{
			return;
		}

		const int index = RandomInRange(0, static_cast<int>(mRewards.size()));
		const Weak<Reward> newReward = mRewards[index](GetWorld());
		newReward.lock()->SetActorLocation(GetActorLocation());
	}
}
