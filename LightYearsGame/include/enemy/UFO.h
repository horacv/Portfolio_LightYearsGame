#ifndef LY_UFO_H
#define LY_UFO_H

#include "EnemySpaceship.h"

#include "weapon/ProjectileShooter.h"

namespace ly
{
    class UFO final : public EnemySpaceship
    {
    public:
        explicit UFO(World* owningWorld, const sol::table& config = sol::lua_nil);
        void Tick(float deltaTime) override;

    private:

        Unique<ProjectileShooter> mShooter1;
        Unique<ProjectileShooter> mShooter2;
        Unique<ProjectileShooter> mShooter3;

        float mRotationSpeed;

        void Shoot() override;
    };
}
#endif
