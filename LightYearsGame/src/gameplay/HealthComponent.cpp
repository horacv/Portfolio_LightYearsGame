#include "gameplay/HealthComponent.h"

namespace ly
{
    HealthComponent::HealthComponent(const float initHealth, const float maxHealth)
    : mHealth(initHealth)
    , mMaxHealth(maxHealth)
    {}

    void HealthComponent::SetInitialHealth(const float initHealth, const float maxHealth)
    {
        if (maxHealth < initHealth || initHealth <= 0)
        {
            return;
        }
        mHealth = initHealth;
        mMaxHealth = maxHealth;
    }

    void HealthComponent::ChangeHealth(const float amount)
    {
        if (amount == 0 || mHealth == 0)
        {
            return;
        }

        mHealth += amount;

        if (amount < 0)
        {
            if (mHealth <= 0)
            {
                EmptyHealth();
            }
            else
            {
                TakeDamage(amount);
            }
        }
        else
        {
           RegenerateHealth(amount);
        }
    }

    void HealthComponent::EmptyHealth()
    {
        mHealth = 0;
        onHealthDepleted.Broadcast();
    }

    void HealthComponent::TakeDamage(const float amount)
    {
        onReceivedDamage.Broadcast(amount, mHealth, mMaxHealth);
        onHealthChanged.Broadcast(amount, mHealth, mMaxHealth);
    }

    void HealthComponent::RegenerateHealth(const float amount)
    {
        mHealth += amount;

        if (mHealth > mMaxHealth)
        {
            mHealth = mMaxHealth;
        }
        onHealthChanged.Broadcast(amount, mHealth, mMaxHealth);
    }
}
