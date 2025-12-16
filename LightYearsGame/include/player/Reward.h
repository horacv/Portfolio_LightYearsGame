#ifndef LY_REWARD_H
#define LY_REWARD_H

#include "framework/Actor.h"

namespace ly
{
    class Reward;
    class PlayerSpaceship;

    using RewardFactoryFunction = std::function<Weak<Reward>(World*)>;
    using RewardCallback = std::function<void(PlayerSpaceship*)>;
    using RewardFactories = Map<std::string, RewardFactoryFunction>;

    /**/
    class Reward final : public Actor
    {
    public:
        explicit Reward(World* owningWorld, const std::string& texturePath = "",
            RewardCallback rewardCallback = RewardCallback(), float speed = 200.f);

        void BeginPlay() override;
        void Tick(float deltaTime) override;

        void OnActorBeginOverlap(Actor* other) override;

    private:

        float mSpeed;
        RewardCallback mRewardCallback;
    };

    const RewardFactories& GetAvailableRewardFactories();

    // FACTORY FUNCTIONS:

    Weak<Reward> CreateReward(World* world, const std::string& texturePath, const RewardCallback& rewardCallback);

    Weak<Reward> CreateHealthReward(World* world);
    Weak<Reward> CreateLifeReward(World* world);
    Weak<Reward> CreateTriProjectileShooterReward(World* world);
    Weak<Reward> CreateWiperReward(World* world);

    // CALLBACKS:

    void RewardHealth(PlayerSpaceship* playerSpaceship);
    void RewardLife(const PlayerSpaceship * playerSpaceship);
    void RewardTriProjectileShooter(PlayerSpaceship* playerSpaceship);
    void RewardWiper(PlayerSpaceship* playerSpaceship);
}

#endif
