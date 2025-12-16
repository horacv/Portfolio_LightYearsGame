#ifndef LY_HEXAGON_H
#define LY_HEXAGON_H

#include "EnemySpaceship.h"

#include "weapon/ProjectileShooter.h"

namespace ly
{
    class Hexagon final : public EnemySpaceship
    {
    public:
        explicit Hexagon(World* owningWorld, const sol::table& config = sol::lua_nil);

        void Tick(float deltaTime) override;

    private:

        Unique<ProjectileShooter> mShooterFL;
        Unique<ProjectileShooter> mShooterFR;
        Unique<ProjectileShooter> mShooterF;
        Unique<ProjectileShooter> mShooterR;
        Unique<ProjectileShooter> mShooterRL;
        Unique<ProjectileShooter> mShooterRR;

        void Shoot() override;
    };
}
#endif
