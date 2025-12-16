#include "enemy/TwinBlade.h"

#include "weapon/ProjectileShooter.h"

namespace ly
{
    TwinBlade::TwinBlade(World* owningWorld, const sol::table& config)
    : EnemySpaceship(owningWorld, config)
    , mShooterLeft(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_left"].get_or<sol::table>(sol::lua_nil)))
    , mShooterRight(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_right"].get_or<sol::table>(sol::lua_nil)))
    {}

    void TwinBlade::Tick(const float deltaTime)
    {
        EnemySpaceship::Tick(deltaTime);
        Shoot();
    }

    void TwinBlade::Shoot()
    {
        EnemySpaceship::Shoot();

        mShooterLeft->Shoot();
        mShooterRight->Shoot();
    }
}
