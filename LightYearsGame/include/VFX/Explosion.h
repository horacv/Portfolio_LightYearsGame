#ifndef LY_EXPLOSION_H
#define LY_EXPLOSION_H

#include "framework/Core.h"
#include "sol/table.hpp"
#include <SFML/Graphics.hpp>

namespace ly
{
    class World;

    class Explosion
    {
    public:
        explicit Explosion(const sol::table& config = sol::lua_nil);

        void SpawnExplosion(World* world, sf::Vector2f location) const;

    private:
        int mParticleAmount;
        float mLifetimeMin;
        float mLifetimeMax;
        float mSizeMin;
        float mSizeMax;
        float mSpeedMin;
        float mSpeedMax;
        sf::Color mParticleColor;
        List<std::string> mParticleTexturePaths;
    };
}

#endif
