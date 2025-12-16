#ifndef LY_HEALTH_COMPONENT_H
#define LY_HEALTH_COMPONENT_H

#include "framework/Delegate.h"

namespace ly
{
    /**/
    class HealthComponent final
    {
    public:
        HealthComponent(float initHealth, float maxHealth);
        ~HealthComponent() = default;

        [[nodiscard]] float GetHealth() const { return mHealth; }
        [[nodiscard]] float GetMaxHealth() const { return mMaxHealth; }

        void SetInitialHealth(float initHealth, float maxHealth);
        void ChangeHealth(float amount);
        void EmptyHealth();
        void TakeDamage(float amount);
        void RegenerateHealth(float amount);

        // Signature<Amount, Current Health, Max Health>
        Delegate<float, float, float> onHealthChanged;
        // Signature<Amount, Current Health, Max Health>
        Delegate<float, float, float> onReceivedDamage;
        // Sig()
        Delegate<> onHealthDepleted;

    private:
        float mHealth;
        float mMaxHealth;
    };
}

#endif
