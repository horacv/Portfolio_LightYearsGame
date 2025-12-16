#ifndef LY_TRI_PROJECTILE_SHOOTER_H
#define LY_TRI_PROJECTILE_SHOOTER_H

#include "ProjectileShooter.h"

namespace ly
{
    /**/
    class TriProjectileShooter final : public Shooter
    {
    public:
        explicit TriProjectileShooter(Actor* owner, const sol::table& config = sol::lua_nil);

        ProjectileShooter mShooterCenter;
        ProjectileShooter mShooterLeft;
        ProjectileShooter mShooterRight;

        ProjectileShooter mMaxLevelShooterLeft;
        ProjectileShooter mMaxLevelShooterRight;

        void IncrementLevel(int amount) override;
        void SetLevel(int level) override;

        std::string GetTypeName() override { return "TriProjectileShooter"; }

    private:

        void Shoot_Implementation() override;
    };
}
#endif

