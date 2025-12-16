#ifndef LY_WIPER_H
#define LY_WIPER_H

#include "Shooter.h"

#include "ProjectileShooter.h"

namespace ly
{
    /**/
    class Wiper final : public Shooter
    {
    public:
        explicit Wiper(Actor* owner, sol::table config = sol::lua_nil);

        void IncrementLevel(int amount) override;
        void SetLevel(int level) override;

        std::string GetTypeName() override { return "Wiper"; }

    private:

        float mWidth;

        ProjectileShooter mShooter1;
        ProjectileShooter mShooter2;
        ProjectileShooter mShooter3;
        ProjectileShooter mShooter4;

        ProjectileShooter mMaxLevelShooterLeft;
        ProjectileShooter mMaxLevelShooterRight;

        void Shoot_Implementation() override;
    };
}
#endif
