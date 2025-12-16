#include "spaceship/Spaceship.h"

#include "VFX/Explosion.h"
#include "framework/AudioEngine.h"
#include "framework/MathUtility.h"

namespace ly
{

    Spaceship::Spaceship(World* owningWorld, const sol::table& config)
    : Actor(owningWorld, config["default_texture"].get_or<std::string>(""))
    , mVelocity(sf::Vector2f(config["velocity"]["x"].get_or<float>(0.0), config["velocity"]["y"].get_or<float>(0.0)))
    , mHealthComponent(config["init_health"].get_or<float>(100.0), config["max_health"].get_or<float>(100.0))
    , mBlinkColorOffset(sf::Color::Red)
    , mBlinkTime(0.f)
    , mBlinkDuration(config["on_damage_blink_duration"].get_or<float>(0.3))
    , mExplosionSFX(config["explosion_sfx"].get_or<std::string>(""))
    {
        SetActorRotation(config["rotation"].get_or<float>(0));
    }

    void Spaceship::BeginPlay()
    {
        Actor::BeginPlay();
        SetEnablePhysics(true);

        mHealthComponent.onHealthChanged.BindEvent(GetWeakPtr(), &Spaceship::OnHealthChanged);
        mHealthComponent.onReceivedDamage.BindEvent(GetWeakPtr(), &Spaceship::OnReceivedDamage);
        mHealthComponent.onHealthDepleted.BindEvent(GetWeakPtr(), &Spaceship::OnDefeated);
    }

    void Spaceship::Tick(const float deltaTime)
    {
        Actor::Tick(deltaTime);
        UpdateBlink(deltaTime);
        AddActorLocationOffset(GetVelocity() * deltaTime);
    }

    sf::Vector2f Spaceship::GetVelocity() const
    {
        return mVelocity;
    }

    void Spaceship::SetVelocity(const sf::Vector2f newVelocity)
    {
        mVelocity = newVelocity;
    }

    void Spaceship::ApplyDamage(const float damage)
    {
        mHealthComponent.ChangeHealth(-damage);
    }

    void Spaceship::OnHealthChanged(const float amount, const float health, const float maxHealth)
    {

    }

    void Spaceship::OnReceivedDamage(float amount, float health, float maxHealth)
    {
        Blink();
    }

    void Spaceship::OnDefeated()
    {
        const World* world = GetWorld();
        sol::state& luaState = world->GetApplication()->GetLuaState();
        const auto explosion = std::make_unique<Explosion>(luaState["current_level"]["vfx"]["default_explosion_vfx"].get<sol::table>());
        explosion->SpawnExplosion(GetWorld(), GetActorLocation());

        (void)AudioEngine::PlayEventAtLocation(mExplosionSFX, AudioVector2D(GetActorLocation().x, GetActorLocation().y));
        Destroy();
    }

    void Spaceship::Blink()
    {
        if (mBlinkTime > 0)
        {
            return;
        }
        mBlinkTime = mBlinkDuration;
    }

    void Spaceship::UpdateBlink(const float deltaTime)
    {
        if (mBlinkTime <= 0)
        {
            return;
        }

        mBlinkTime -= deltaTime;
        mBlinkTime = mBlinkTime < 0.f ? 0.f : mBlinkTime;

        GetSprite().setColor(LerpColor(sf::Color::White, mBlinkColorOffset, mBlinkTime));
    }
}
