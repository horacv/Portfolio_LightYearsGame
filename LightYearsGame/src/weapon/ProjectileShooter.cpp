#include "weapon/ProjectileShooter.h"

#include "framework/Actor.h"
#include "framework/World.h"
#include "weapon/Projectile.h"

namespace ly
{
    ProjectileShooter::ProjectileShooter(Actor* owner, const sol::table& config)
    : Shooter(owner, config)
    , mCooldownTime(config["cooldown_time"].get_or<float>(0.2))
    , mLocalPositionOffset(sf::Vector2f(config["position_offset"]["x"].get_or<float>(0.0), config["position_offset"]["y"].get_or<float>(0.0)))
    , mLocalRotationOffset(config["rotation_offset"].get_or<float>(0.0))
    , mProjectileTexturePath(config["projectile"]["texture"].get_or<std::string>(""))
    , mProjectileInitSpeed(config["projectile"]["default_speed"].get_or<float>(600))
    , mProjectileInitDamage(config["projectile"]["default_damage"].get_or<float>(10))
    {}

    bool ProjectileShooter::CanShoot() const
    {
        if (const auto currentLevel = static_cast<float>(GetCurrentLevel());
            mCooldownClock.getElapsedTime().asSeconds() > mCooldownTime / currentLevel)
        {
            return true;
        }
        return false;
    }

    bool ProjectileShooter::IsCoolingDown() const
    {
        return Shooter::IsCoolingDown();
    }

    void ProjectileShooter::Shoot_Implementation()
    {
        const sf::Vector2f ownerForwardVector = GetOwner()->GetForwardVector();
        const sf::Vector2f ownerRightVector = GetOwner()->GetRightVector();
        const sf::Vector2f ownerLocation = GetOwner()->GetActorLocation();
        const auto spawnLocation = sf::Vector2f(ownerLocation + ownerForwardVector * mLocalPositionOffset.x
            + ownerRightVector * mLocalPositionOffset.y);
        const float ownerRotation = GetOwner()->GetActorRotation();
        const float spawnRotation = ownerRotation + mLocalRotationOffset;


        mCooldownClock.restart();

        World* world = GetOwner()->GetWorld();

        const auto newProjectile = world->SpawnActor<Projectile>(GetOwner(), mProjectileTexturePath, mProjectileInitSpeed, mProjectileInitDamage);

        newProjectile.lock()->SetActorLocation(spawnLocation);
        newProjectile.lock()->SetActorRotation(spawnRotation);
        (void)PlayMuzzleSFX();
    }
}