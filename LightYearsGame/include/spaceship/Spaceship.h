#ifndef LY_SPACESHIP_H
#define LY_SPACESHIP_H

#include "framework/Actor.h"

#include "gameplay/HealthComponent.h"

namespace ly
{
    /**/
    class Spaceship : public Actor
    {
    public:
        explicit Spaceship(World* owningWorld, const sol::table& config = sol::lua_nil);

        void BeginPlay() override;
        void Tick(float deltaTime) override;

        sf::Vector2f GetVelocity() const;
        HealthComponent& GetHealthComponent() { return mHealthComponent; }

        void SetVelocity(sf::Vector2f newVelocity);

        void ApplyDamage(float damage) override;

        void SetExplosionSFX(const std::string& explosionSFX) { mExplosionSFX = explosionSFX; }

    protected:
        virtual void Shoot() {}

        virtual void OnDefeated();

    private:
        sf::Vector2f mVelocity;
        HealthComponent mHealthComponent;
        sf::Color mBlinkColorOffset;
        float mBlinkTime;
        float mBlinkDuration;
        std::string mExplosionSFX;

        virtual void OnHealthChanged(float amount, float health, float maxHealth);
        virtual void OnReceivedDamage(float amount, float health, float maxHealth);
        virtual void Blink();
        virtual void UpdateBlink(float deltaTime);
    };
}
#endif
