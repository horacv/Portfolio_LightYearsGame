#include "player/Reward.h"

#include "framework/AudioEngine.h"
#include "framework/World.h"
#include "player/Player.h"
#include "player/PlayerManager.h"
#include "player/PlayerSpaceship.h"
#include "weapon/TriProjectileShooter.h"
#include "weapon/Wiper.h"

namespace ly
{
    Reward::Reward(World *owningWorld, const std::string &texturePath, RewardCallback rewardCallback, const float speed)
    : Actor(owningWorld, texturePath)
    , mSpeed(speed)
    , mRewardCallback(std::move(rewardCallback))
    {
        SetActorRotation(-90);
    }

    void Reward::BeginPlay()
    {
        Actor::BeginPlay();
        SetEnablePhysics(true);
    }

    void Reward::Tick(const float deltaTime)
    {
        Actor::Tick(deltaTime);
        AddActorLocationOffset(GetForwardVector() * -1.f * mSpeed * deltaTime);
    }

    void Reward::OnActorBeginOverlap(Actor* other)
    {
        if (!other || other->IsPendingDestroy())
        {
            return;
        }

        Player* player;
        if (!PlayerManager::Get().GetPlayer(player, 0))
        {
            return;
        }

        const Weak<PlayerSpaceship> playerSpaceshipWeak = player->GetCurrentPlayerSpaceship();

        if (playerSpaceshipWeak.expired())
        {
            return;
        }

        PlayerSpaceship* playerSpaceship = playerSpaceshipWeak.lock().get();
        if (other->GetUniqueID() == playerSpaceshipWeak.lock()->GetUniqueID())
        {
            mRewardCallback(playerSpaceship);
            Destroy();
        }
    }

    const RewardFactories& GetAvailableRewardFactories()
    {
        static const RewardFactories AvailableRewards = {
            {"health", CreateHealthReward},
            {"life", CreateLifeReward},
            {"weapon_wiper", CreateWiperReward},
            {"weapon_tri_projectile_shooter", CreateTriProjectileShooterReward}
        };

        return AvailableRewards;
    }

    // FACTORY FUNCTIONS:

    Weak<Reward> CreateReward(World* world, const std::string &texturePath, const RewardCallback& rewardCallback)
    {
        return world->SpawnActor<Reward>(texturePath, rewardCallback);
    }

    Weak<Reward> CreateHealthReward(World* world)
    {
        sol::state& luaState = world->GetApplication()->GetLuaState();
        return CreateReward(world, luaState["assets"]["textures"]["reward_health"], RewardHealth);
    }

    Weak<Reward> CreateLifeReward(World* world)
    {
        sol::state& luaState = world->GetApplication()->GetLuaState();
        return CreateReward(world, luaState["assets"]["textures"]["reward_life"], RewardLife);
    }

    Weak<Reward> CreateTriProjectileShooterReward(World* world)
    {
        sol::state& luaState = world->GetApplication()->GetLuaState();
        return CreateReward(world, luaState["assets"]["textures"]["reward_weapon_tri_shooter"], RewardTriProjectileShooter);
    }

    Weak<Reward> CreateWiperReward(World* world)
    {
        sol::state& luaState = world->GetApplication()->GetLuaState();
        return CreateReward(world, luaState["assets"]["textures"]["reward_weapon_wiper"], RewardWiper);
    }

    // CALLBACKS:

    void RewardHealth(PlayerSpaceship* playerSpaceship)
    {
        static float RewardHealth = 10.f;

        if (!(playerSpaceship && !playerSpaceship->IsPendingDestroy()))
        {
            return;
        }

        playerSpaceship->GetHealthComponent().ChangeHealth(RewardHealth);

        const sol::state& luaState = playerSpaceship->GetLuaState();
        AudioEngine::PlayEvent(luaState["player"]["reward_health_sfx"].get_or<std::string>(""));
    }

    void RewardLife(const PlayerSpaceship* playerSpaceship)
    {
        Player* player;
        if (!PlayerManager::Get().GetPlayer(player, 0))
        {
            return;
        }

        if (player->GetCurrentPlayerSpaceship().lock()->GetUniqueID() == playerSpaceship->GetUniqueID())
        {
            player->AddLifeCount(1);
        }

        const sol::state& luaState = playerSpaceship->GetLuaState();
        AudioEngine::PlayEvent(luaState["player"]["reward_life_sfx"].get_or<std::string>(""));
    }

    void RewardTriProjectileShooter(PlayerSpaceship* playerSpaceship)
    {
        if (!(playerSpaceship && !playerSpaceship->IsPendingDestroy()))
        {
            return;
        }

        sol::state& luaState = playerSpaceship->GetLuaState();
        playerSpaceship->SetShooter(make_unique<TriProjectileShooter>(playerSpaceship, luaState["player"]["weapons"]["tri_projectile_shooter"].get_or<sol::table>(sol::lua_nil)));
    }

    void RewardWiper(PlayerSpaceship* playerSpaceship)
    {
        if (!(playerSpaceship && !playerSpaceship->IsPendingDestroy()))
        {
            return;
        }

        sol::state& luaState = playerSpaceship->GetLuaState();
        playerSpaceship->SetShooter(make_unique<Wiper>(playerSpaceship, luaState["player"]["weapons"]["wiper"].get_or<sol::table>(sol::lua_nil)));
    }
}
