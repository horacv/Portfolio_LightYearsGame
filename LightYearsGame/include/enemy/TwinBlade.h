#ifndef LY_TWIN_BLADE_H
#define LY_TWIN_BLADE_H

#include "EnemySpaceship.h"

#include "weapon/ProjectileShooter.h"

namespace ly
{
    class TwinBlade final : public EnemySpaceship
    {
    public:
        explicit TwinBlade(World* owningWorld, const sol::table& config = sol::lua_nil);

        void Tick(float deltaTime) override;
        void Shoot() override;

    private:

        Unique<ProjectileShooter> mShooterLeft;
        Unique<ProjectileShooter> mShooterRight;
    };
}
#endif