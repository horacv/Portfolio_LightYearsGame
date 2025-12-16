#ifndef LY_BOSS_H
#define LY_BOSS_H

#include "EnemySpaceship.h"

#include "weapon/ProjectileShooter.h"
#include "weapon/TriProjectileShooter.h"
#include "weapon/Wiper.h"

namespace ly
{
    class Boss final : public EnemySpaceship
    {
    public:
        explicit Boss(World* world, const sol::table& config = sol::lua_nil);

        void BeginPlay() override;
        void Tick(float deltaTime) override;

    private:
        float mSpeed;
        float mBaseSpeed;
        float mSwitchDistanceToEdge;

        int mStage;

        ProjectileShooter mBaseShooterLeft;
        ProjectileShooter mBaseShooterRight;
        TriProjectileShooter mTriShooter;
        Wiper mWiperLeft;
        Wiper mWiperRight;
        ProjectileShooter mFinalStageShooterLeft;
        ProjectileShooter mFinalStageShooterRight;

        void HandleOnHealthChanged(float delta, float currentHealth, float maxHealth);

        void SetStage(int newStage);

        void ShootBaseShooters();
        void ShootFinalStageShooters();
        void ShootTriShooter();
        void ShootWipers();
        void UpdateMovementDirection();
    };
}
#endif
