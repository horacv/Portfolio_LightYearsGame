#ifndef ENGINE_PARTICLE_H
#define ENGINE_PARTICLE_H

#include "framework/Actor.h"

namespace ly
{
    /**/
    class Particle final : public Actor
    {
    public:
        explicit Particle(World* owningWorld, const std::string& texturePath = "");

        void BeginPlay() override;
        void Tick(float deltaTime) override;

        void SetRandomVelocity(float min, float max);
        void SetRandomSize(float min, float max);
        void SetRandomLifetime(float min, float max);

        void Move(float deltaTime);
        void Fade();

    private:
        sf::Vector2f mVelocity;
        float mLifetime;
        sf::Clock mTimer;
    };
}
#endif
