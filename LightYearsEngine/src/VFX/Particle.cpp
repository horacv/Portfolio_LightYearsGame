#include "VFX/Particle.h"

#include "framework/MathUtility.h"

namespace ly
{
    Particle::Particle(World* owningWorld, const std::string &texturePath)
    : Actor(owningWorld, texturePath)
    , mLifetime(5.f)
    {
        SetEnablePhysics(false);
    }

    void Particle::BeginPlay()
    {
        Actor::BeginPlay();
    }

    void Particle::Tick(const float deltaTime)
    {
        Actor::Tick(deltaTime);

        Move(deltaTime);
        Fade();

        if (mTimer.getElapsedTime().asSeconds() > mLifetime)
        {
            Destroy();
        }
    }

    void Particle::SetRandomVelocity(const float min, const float max)
    {
        mVelocity = RandomUnitVector2f() * RandomInRange(min, max);
    }

    void Particle::SetRandomSize(const float min, const float max)
    {
        const float randomSize = RandomInRange(min, max);
        GetSprite().setScale(sf::Vector2f(randomSize, randomSize));
    }

    void Particle::SetRandomLifetime(const float min, const float max)
    {
        mLifetime = RandomInRange(min, max);
    }

    void Particle::Move(const float deltaTime)
    {
        AddActorLocationOffset(mVelocity * deltaTime);
    }

    void Particle::Fade()
    {
        if (mLifetime <= 0)
        {
            return;
        }

        const float elapsedTime = mTimer.getElapsedTime().asSeconds();
        const float alpha = elapsedTime / mLifetime;
        GetSprite().setColor(LerpColor(GetSprite().getColor(), sf::Color::Transparent, alpha));
        GetSprite().setScale(LerpVector2(GetSprite().getScale(), sf::Vector2f(0.f, 0.f), alpha));
    }
}
