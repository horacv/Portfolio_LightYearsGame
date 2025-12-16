#include "enemy/Hexagon.h"

#include "weapon/ProjectileShooter.h"

namespace ly
{
    Hexagon::Hexagon(World* owningWorld, const sol::table& config)
    : EnemySpaceship(owningWorld, config)
    , mShooterFL(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_front_left"].get_or<sol::table>(sol::lua_nil)))
    , mShooterFR(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_front_right"].get_or<sol::table>(sol::lua_nil)))
    , mShooterF(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_front"].get_or<sol::table>(sol::lua_nil)))
    , mShooterR(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_rear"].get_or<sol::table>(sol::lua_nil)))
    , mShooterRL(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_rear_left"].get_or<sol::table>(sol::lua_nil)))
    , mShooterRR(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_rear_right"].get_or<sol::table>(sol::lua_nil)))
    {}

    void Hexagon::Tick(const float deltaTime)
    {
        EnemySpaceship::Tick(deltaTime);
        Shoot();
    }

    void Hexagon::Shoot()
    {
        EnemySpaceship::Shoot();

        mShooterFL->Shoot();
        mShooterFR->Shoot();
        mShooterF->Shoot();
        mShooterR->Shoot();
        mShooterRL->Shoot();
        mShooterRR->Shoot();
    }
}
