#ifndef LY_SHOOTER_H
#define LY_SHOOTER_H

#include "framework/Actor.h"

namespace ly
{
    /**/
    class Shooter
    {
    protected:
        explicit Shooter(Actor* owner, const sol::table& config = sol::lua_nil);

    public:
        virtual ~Shooter() = default;

        [[nodiscard]] Actor* GetOwner() const { return mOwner; }

        [[nodiscard]] int GetCurrentLevel() const { return mCurrentLevel; }
        [[nodiscard]] int GetMaxLevel() const { return mMaxLevel; }

        void Shoot();

        virtual void IncrementLevel(int amount);
        virtual void SetLevel(int level);

        [[nodiscard]] virtual bool CanShoot() const { return true; }
        [[nodiscard]] virtual bool IsCoolingDown() const { return false; }

        void SetMuzzleSFX(const std::string& studioPath) { mMuzzleSFX = studioPath; }

        virtual std::string GetTypeName() = 0;

        bool PlayMuzzleSFX() const;
        bool PlayLevelUpSFX() const;
        bool PlayOnEquipUpSFX() const;


    private:
        Actor* mOwner;

        int mCurrentLevel;
        int mMaxLevel;

        std::string mMuzzleSFX;
        std::string mLevelUpSFX;
        std::string mOnEquipSFX;

        virtual void Shoot_Implementation() = 0;
    };
}
#endif
