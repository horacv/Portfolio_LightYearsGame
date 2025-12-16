#include "VFX/Explosion.h"

#include "framework/MathUtility.h"
#include "VFX/Particle.h"

namespace ly
{
    Explosion::Explosion(const sol::table& config)
    : mParticleAmount(config["particles_amount"].get_or(0))
    , mLifetimeMin(config["lifetime_min"].get_or<float>(0))
    , mLifetimeMax(config["lifetime_max"].get_or<float>(0))
    , mSizeMin(config["size_min"].get_or<float>(0))
    , mSizeMax(config["size_max"].get_or<float>(0))
    , mSpeedMin(config["speed_min"].get_or<float>(0))
    , mSpeedMax(config["speed_max"].get_or<float>(0))
    , mParticleColor(sf::Color(config["particles_color"]["r"].get_or(0), config["particles_color"]["g"].get_or(0),
        config["particles_color"]["b"].get_or(0), config["particles_color"]["a"].get_or(0)))
    {
        List<std::string> textures;
        for (auto& texture : config["textures"].get<sol::table>())
        {
            textures.push_back(texture.second.as<std::string>());
        }
        mParticleTexturePaths = textures;
    }

    void Explosion::SpawnExplosion(World* world, const sf::Vector2f location) const
    {
        if (!world)
        {
            return;
        }

        for (int i = 0; i < mParticleAmount; ++i)
        {
            const int randomIndex = RandomInRange(0, static_cast<int>(mParticleTexturePaths.size()));
            const std::string particleTexturePath = mParticleTexturePaths[randomIndex];

            if (particleTexturePath.empty())
            {
                return;
            }

            Weak<Particle> newParticleWeakPtr = world->SpawnActor<Particle>(particleTexturePath);
            const Shared<Particle> newParticleSharedPtr = newParticleWeakPtr.lock();

            newParticleSharedPtr->SetActorLocation(location);
            newParticleSharedPtr->SetRandomVelocity(mSpeedMin, mSpeedMax);
            newParticleSharedPtr->SetRandomSize(mSizeMin, mSizeMax);
            newParticleSharedPtr->SetRandomLifetime(mLifetimeMin, mLifetimeMax);
            newParticleSharedPtr->GetSprite().setColor(mParticleColor);
        }
    }
}
