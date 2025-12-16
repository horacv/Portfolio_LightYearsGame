#ifndef LY_BULLET_H
#define LY_BULLET_H

#include "framework/Actor.h"

namespace ly
{
    class Projectile final : public Actor
    {
    public:
        Projectile(World* world, Actor* owningActor, const std::string& texturePath, float speed, float damage);

        void BeginPlay() override;
        void Tick(float deltaTime) override;

        float GetDamage() const { return mDamage; }

        void SetSpeed(const float newSpeed) { mSpeed = newSpeed; }
        void SetDamage(const float newDamage) { mDamage = newDamage; }

        void OnActorBeginOverlap(Actor* other) override;

    private:
        Actor* mOwner;
        float mSpeed;
        float mDamage;

        void Move(float deltaTime);
    };
}
#endif
