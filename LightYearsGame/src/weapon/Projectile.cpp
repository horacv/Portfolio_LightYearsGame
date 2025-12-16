#include "weapon/Projectile.h"

#include "framework/Actor.h"

namespace ly
{
    Projectile::Projectile(World* world, Actor* owningActor, const std::string &texturePath, const float speed, const float damage)
    : Actor(world, texturePath)
    , mOwner(owningActor)
    , mSpeed(speed)
    , mDamage(damage)
    {
        SetTeamID(mOwner->GetTeamID());
    }

    void Projectile::BeginPlay()
    {
        Actor::BeginPlay();

        SetEnablePhysics(true);
    }

    void Projectile::Tick(const float deltaTime)
    {
        Actor::Tick(deltaTime);
        Move(deltaTime);

        if (IsActorOutOfWindowBounds())
        {
            Destroy();
        }
    }

    void Projectile::OnActorBeginOverlap(Actor* other)
    {
        if (!other)
        {
            return;
        }

        if (IsHostile(other))
        {
            other->ApplyDamage(GetDamage());
            Destroy();
        }

        Actor::OnActorBeginOverlap(other);
    }

    void Projectile::Move(const float deltaTime)
    {
        sf::Vector2f LocationOffset = GetForwardVector() * mSpeed * deltaTime;
        AddActorLocationOffset(LocationOffset);
    }
}