#include "enemy/Boss.h"

#include "framework/Application.h"
#include "framework/MathUtility.h"
#include "framework/World.h"

namespace ly
{
    Boss::Boss(World* world, const sol::table& config)
    : EnemySpaceship(world, config)
    , mSpeed(config["base_speed"].get_or<float>(100.0))
    , mBaseSpeed(config["base_speed"].get_or<float>(100.0))
    , mSwitchDistanceToEdge(config["distance_to_edge_to_change_direction"].get_or<float>(100.0))
    , mStage(0)
    , mBaseShooterLeft(this, config["weapons"]["base_shooter_left"].get_or<sol::table>(sol::lua_nil))
    , mBaseShooterRight(this, config["weapons"]["base_shooter_right"].get_or<sol::table>(sol::lua_nil))
    , mTriShooter(this, config["weapons"]["tri_projectile_shooter"].get_or<sol::table>(sol::lua_nil))
    , mWiperLeft(this, config["weapons"]["wiper_left"].get_or<sol::table>(sol::lua_nil))
    , mWiperRight(this, config["weapons"]["wiper_right"].get_or<sol::table>(sol::lua_nil))
    , mFinalStageShooterLeft(this, config["weapons"]["max_level_shooter_left"].get_or<sol::table>(sol::lua_nil))
    , mFinalStageShooterRight(this, config["weapons"]["max_level_shooter_right"].get_or<sol::table>(sol::lua_nil))
    {
        SetVelocity(sf::Vector2f(mSpeed, 0.f));
        SetStage(config["init_stage"].get_or(1));
    }

    void Boss::BeginPlay()
    {
        EnemySpaceship::BeginPlay();

        GetHealthComponent().SetInitialHealth(3000.f, 3000.f);
        GetHealthComponent().onHealthChanged.BindEvent(GetWeakPtr(), &Boss::HandleOnHealthChanged);
    }

    void Boss::Tick(const float deltaTime)
    {
        EnemySpaceship::Tick(deltaTime);
        UpdateMovementDirection();

        ShootBaseShooters();
        ShootTriShooter();
        ShootWipers();

        if (mStage >= 4)
        {
            ShootFinalStageShooters();
        }
    }

    void Boss::HandleOnHealthChanged(const float delta, const float currentHealth, const float maxHealth)
    {
        const float normalizedHealth = NormalizeFloat(currentHealth, 0, maxHealth);
        if (normalizedHealth < 0.7f && normalizedHealth > 0.5f && mStage <= 1)
        {
            SetStage(2);
        }
        else if (normalizedHealth < 0.5f && normalizedHealth > 0.25f && mStage <= 2)
        {
            SetStage(3);
        }
        else if (normalizedHealth < 0.25f && mStage <= 3)
        {
            SetStage(4);
        }
    }

    void Boss::SetStage(const int newStage)
    {
        if (mStage == newStage)
        {
            return;
        }

        mStage = newStage;
        mSpeed = mBaseSpeed * static_cast<float>(newStage);
        mBaseShooterLeft.SetLevel(newStage);
        mBaseShooterRight.SetLevel(newStage);
        mTriShooter.SetLevel(newStage);
        mWiperLeft.SetLevel(newStage);
        mWiperRight.SetLevel(newStage);
    }

    void Boss::ShootBaseShooters()
    {
        mBaseShooterLeft.Shoot();
        mBaseShooterRight.Shoot();
    }

    void Boss::ShootFinalStageShooters()
    {
        mFinalStageShooterLeft.Shoot();
        mFinalStageShooterRight.Shoot();
    }

    void Boss::ShootTriShooter()
    {
        mTriShooter.Shoot();
    }

    void Boss::ShootWipers()
    {
        mWiperLeft.Shoot();
        mWiperRight.Shoot();
    }

    void Boss::UpdateMovementDirection()
    {
        if (GetActorLocation().x > static_cast<float>(GetWindowSize().x) - mSwitchDistanceToEdge)
        {
            SetVelocity(sf::Vector2f(-mSpeed, 0.f));
        }
        else if (GetActorLocation().x < mSwitchDistanceToEdge)
        {
            SetVelocity(sf::Vector2f(mSpeed, 0.f));
        }
    }
}

