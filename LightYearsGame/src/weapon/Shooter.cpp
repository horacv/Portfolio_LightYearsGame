#include "weapon/Shooter.h"

#include "framework/AudioEngine.h"

namespace ly
{
    Shooter::Shooter(Actor* owner, const sol::table& config)
    : mOwner(owner)
    , mCurrentLevel(config["level_init"].get_or(1))
    , mMaxLevel(config["level_max"].get_or(4))
    , mMuzzleSFX(config["muzzle_sfx"].get_or<std::string>(""))
    , mLevelUpSFX(config["level_up_sfx"].get_or<std::string>(""))
    , mOnEquipSFX(config["on_equip_sfx"].get_or<std::string>(""))
    {}

    void Shooter::Shoot()
    {
        if (CanShoot() && !IsCoolingDown())
        {
            Shoot_Implementation();
        }
    }

    void Shooter::IncrementLevel(const int amount)
    {
        int newAmount = mCurrentLevel + amount;

        if (newAmount > mMaxLevel)
        {
            newAmount = mMaxLevel;
        }

        mCurrentLevel = newAmount;
    }

    void Shooter::SetLevel(const int level)
    {
        mCurrentLevel = level;
    }

    bool Shooter::PlayMuzzleSFX() const
    {
        if (mMuzzleSFX.empty())
        {
            return false;
        }

        return AudioEngine::PlayEventAtLocation(mMuzzleSFX,
            AudioVector2D(GetOwner()->GetActorLocation().x, GetOwner()->GetActorLocation().y)) != nullptr;
    }
    bool Shooter::PlayLevelUpSFX() const
    {
        if (mMuzzleSFX.empty())
        {
            return false;
        }

        return AudioEngine::PlayEventAtLocation(mLevelUpSFX,
            AudioVector2D(GetOwner()->GetActorLocation().x, GetOwner()->GetActorLocation().y)) != nullptr;
    }

    bool Shooter::PlayOnEquipUpSFX() const
    {
        if (mMuzzleSFX.empty())
        {
            return false;
        }

        return AudioEngine::PlayEventAtLocation(mOnEquipSFX,
            AudioVector2D(GetOwner()->GetActorLocation().x, GetOwner()->GetActorLocation().y)) != nullptr;
    }
}
