#include "enemy/UFO.h"

#include "weapon/ProjectileShooter.h"

namespace ly
{
    UFO::UFO(World* owningWorld, const sol::table& config)
    : EnemySpaceship(owningWorld, config)
    , mShooter1(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_1"].get_or<sol::table>(sol::lua_nil)))
    , mShooter2(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_2"].get_or<sol::table>(sol::lua_nil)))
    , mShooter3(make_unique<ProjectileShooter>(this, config["weapons"]["shooter_3"].get_or<sol::table>(sol::lua_nil)))
    , mRotationSpeed(config["rotation_speed"].get_or<float>(200))
    {}

    void UFO::Tick(const float deltaTime)
    {
        EnemySpaceship::Tick(deltaTime);

        Shoot();
        AddActorRotationOffset(mRotationSpeed * deltaTime);
    }

    void UFO::Shoot()
    {
        EnemySpaceship::Shoot();

        mShooter1->Shoot();
        mShooter2->Shoot();
        mShooter3->Shoot();
    }
}
