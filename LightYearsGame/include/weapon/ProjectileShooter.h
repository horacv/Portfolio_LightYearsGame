#ifndef LY_PROJECTILE_SHOOTER_H
#define LY_PROJECTILE_SHOOTER_H

#include "Shooter.h"

namespace ly
{
    /**/
    class ProjectileShooter final : public Shooter
    {
    public:
        explicit ProjectileShooter(Actor* owner, const sol::table& config = sol::lua_nil);

        [[nodiscard]] bool CanShoot() const override;
        [[nodiscard]] bool IsCoolingDown() const override;

        void SetProjectileTexturePath(const std::string& path) { mProjectileTexturePath = path; }

        std::string GetTypeName() override { return "ProjectileShooter"; }

    private:
        sf::Clock mCooldownClock;
        float mCooldownTime;

        sf::Vector2f mLocalPositionOffset;
        float mLocalRotationOffset;

        std::string mProjectileTexturePath;
        float mProjectileInitSpeed;
        float mProjectileInitDamage;

        void Shoot_Implementation() override;
    };
}
#endif
