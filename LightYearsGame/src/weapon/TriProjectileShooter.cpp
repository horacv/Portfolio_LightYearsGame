#include "weapon/TriProjectileShooter.h"

namespace ly
{
    TriProjectileShooter::TriProjectileShooter(Actor* owner, const sol::table& config)
    : Shooter(owner, config)
    , mShooterCenter(owner, config["center"].get_or<sol::table>(sol::lua_nil))
    , mShooterLeft(owner, config["left"].get_or<sol::table>(sol::lua_nil))
    , mShooterRight(owner, config["right"].get_or<sol::table>(sol::lua_nil))
    , mMaxLevelShooterLeft(owner, config["left_max_level"].get_or<sol::table>(sol::lua_nil))
    , mMaxLevelShooterRight(owner, config["right_max_level"].get_or<sol::table>(sol::lua_nil))
    {}

    void TriProjectileShooter::IncrementLevel(const int amount)
    {
        Shooter::IncrementLevel(amount);

        mShooterCenter.IncrementLevel(amount);
        mShooterLeft.IncrementLevel(amount);
        mShooterRight.IncrementLevel(amount);
        mMaxLevelShooterLeft.IncrementLevel(amount);
        mMaxLevelShooterRight.IncrementLevel(amount);
    }

    void TriProjectileShooter::SetLevel(const int level)
    {
        Shooter::SetLevel(level);

        mShooterCenter.SetLevel(level);
        mShooterLeft.SetLevel(level);
        mShooterRight.SetLevel(level);
        mMaxLevelShooterLeft.SetLevel(level);
        mMaxLevelShooterRight.SetLevel(level);
    }

    void TriProjectileShooter::Shoot_Implementation()
    {
        mShooterCenter.Shoot();
        mShooterLeft.Shoot();
        mShooterRight.Shoot();

        if (GetCurrentLevel() == GetMaxLevel())
        {
            mMaxLevelShooterLeft.Shoot();
            mMaxLevelShooterRight.Shoot();
        }
    }
}
