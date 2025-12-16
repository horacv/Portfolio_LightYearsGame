#ifndef LY_PLAYER_SPACESHIP_H
#define LY_PLAYER_SPACESHIP_H

#include "spaceship/Spaceship.h"

#include "framework/TimerManager.h"
#include "weapon/Shooter.h"

namespace ly
{

    /**/
    class PlayerSpaceship final : public Spaceship
    {
    public:
        explicit PlayerSpaceship(World* owningWorld, const sol::table& config = sol::lua_nil);

        void Tick(float deltaTime) override;

        float GetSpeed() const { return mSpeed; }
        bool IsInvulnerable() const { return mInvulnerable; }

        void Shoot() override;
        void ApplyDamage(float damage) override;

        void SetSpeed(const float newSpeed) { mSpeed = newSpeed; }
        void SetShooter(Unique<Shooter>&& newShooter);

    private:
        Unique<Shooter> mShooter;
        sf::Vector2f mMoveInput;
        float mSpeed;

        float mInvulnerabilityTime;
        bool mInvulnerable;
        bool bGodModeActive;
        TimerHandle mInvulnerabilityTimer;

        float mInvulnerabilityFlashInterval;
        float mInvulnerabilityFlashDirection;
        float mInvulnerabilityFlashTime;

        void BeginPlay() override;

        void HandleInput();
        void ClampInputOnWindowBorder();
        void NormalizeInput();
        void ConsumeInput();
        void DisableInvulnerability();
        void UpdateInvulnerability(float deltaTime);
    };
}

#endif
