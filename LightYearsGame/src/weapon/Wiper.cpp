#include "weapon/Wiper.h"

namespace ly
{
    Wiper::Wiper(Actor* owner, sol::table config)
    : Shooter(owner, config)
    , mWidth(config["width"].get_or(60.0))
    , mShooter1(owner, config["outer_left"].get_or<sol::table>(sol::lua_nil))
    , mShooter2(owner, config["inner_left"].get_or<sol::table>(sol::lua_nil))
    , mShooter3(owner, config["inner_right"].get_or<sol::table>(sol::lua_nil))
    , mShooter4(owner, config["outer_right"].get_or<sol::table>(sol::lua_nil))
    , mMaxLevelShooterLeft(owner, config["left_max_level"].get_or<sol::table>(sol::lua_nil))
    , mMaxLevelShooterRight(owner, config["right_max_level"].get_or<sol::table>(sol::lua_nil))
    {}

    void Wiper::IncrementLevel(const int amount)
    {
        Shooter::IncrementLevel(amount);

        mShooter1.IncrementLevel(amount);
        mShooter2.IncrementLevel(amount);
        mShooter3.IncrementLevel(amount);
        mShooter4.IncrementLevel(amount);
        mMaxLevelShooterLeft.IncrementLevel(amount);
        mMaxLevelShooterRight.IncrementLevel(amount);
    }

    void Wiper::SetLevel(const int level)
    {
        Shooter::SetLevel(level);

        mShooter1.SetLevel(level);
        mShooter2.SetLevel(level);
        mShooter3.SetLevel(level);
        mShooter4.SetLevel(level);
        mMaxLevelShooterLeft.SetLevel(level);
        mMaxLevelShooterRight.SetLevel(level);
    }

    void Wiper::Shoot_Implementation()
    {
        mShooter1.Shoot();
        mShooter2.Shoot();
        mShooter3.Shoot();
        mShooter4.Shoot();

        if (GetCurrentLevel() == GetMaxLevel())
        {
            mMaxLevelShooterLeft.Shoot();
            mMaxLevelShooterRight.Shoot();
        }
    }
}
