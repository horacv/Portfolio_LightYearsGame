#include "player/PlayerSpaceship.h"

#include "framework/AudioEngine.h"
#include "framework/MathUtility.h"
#include "framework/TimerManager.h"
#include "weapon/ProjectileShooter.h"

namespace ly
{
    PlayerSpaceship::PlayerSpaceship(World* owningWorld, const sol::table& config)
    : Spaceship(owningWorld, config)
    , mShooter(make_unique<ProjectileShooter>(this, config["weapons"]["projectile_shooter"]))
    , mSpeed(config["default_speed"].get_or<float>(200.0))
    , mInvulnerabilityTime(config["default_invulnerability_time"].get_or<float>(1.0))
    , mInvulnerable(true)
    , bGodModeActive(config["god_mode"].get_or(false))
    , mInvulnerabilityFlashInterval(config["invulnerability_flash_interval"].get_or<float>(0.5))
    , mInvulnerabilityFlashDirection(1.f)
    , mInvulnerabilityFlashTime(0.f)
    {
        SetTeamID(config["team_id"].get_or(0));
    }

    void PlayerSpaceship::Tick(const float deltaTime)
    {
        Spaceship::Tick(deltaTime);

        UpdateInvulnerability(deltaTime);
        HandleInput();
        ClampInputOnWindowBorder();
        NormalizeInput();
        ConsumeInput();
    }

    void PlayerSpaceship::Shoot()
    {
        Spaceship::Shoot();

        if (mShooter)
        {
            mShooter->Shoot();
        }
    }

    void PlayerSpaceship::ApplyDamage(const float damage)
    {
        if (mInvulnerable || bGodModeActive)
            return;

        Spaceship::ApplyDamage(damage);
    }

    void PlayerSpaceship::SetShooter(Unique<Shooter>&& newShooter)
    {
        const sol::state& luaState = GetLuaState();

        if (mShooter && mShooter->GetTypeName() == newShooter->GetTypeName())
        {
            mShooter->IncrementLevel(1);

            auto name = luaState["player"]["shooter_level_audio_param"].get_or<std::string>("");
            AudioEngine::SetGlobalParameterByName(luaState["player"]["shooter_level_audio_param"].get_or<std::string>(""), mShooter->GetCurrentLevel());
            (void)mShooter->PlayLevelUpSFX();
            return;
        }
        mShooter = std::move(newShooter);
        AudioEngine::SetGlobalParameterByName(luaState["player"]["shooter_level_audio_param"].get_or<std::string>(""), mShooter->GetCurrentLevel());
        (void)mShooter->PlayOnEquipUpSFX();
    }

    void PlayerSpaceship::BeginPlay()
    {
        Spaceship::BeginPlay();

        TimerManager::Get().SetTimer(GetWeakPtr(), &PlayerSpaceship::DisableInvulnerability, mInvulnerabilityTimer, mInvulnerabilityTime);
    }

    void PlayerSpaceship::HandleInput()
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        {
            mMoveInput.y = -1.0f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        {
            mMoveInput.y = 1.0f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        {
            mMoveInput.x = -1.0f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
            mMoveInput.x = 1.0f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
        {
            Shoot();
        }
    }

    void PlayerSpaceship::ClampInputOnWindowBorder()
    {
        // Check for left and right bounds
        if ((mMoveInput.x <= -1.f && GetActorLocation().x <= 0.f)
        || (mMoveInput.x >= 1.f && GetActorLocation().x >= static_cast<float>(GetWindowSize().x)))
        {
            mMoveInput.x = 0.f;
        }
        // Check for up and down bounds
        if ((mMoveInput.y <= -1.f && GetActorLocation().y <= 0.f)
        || (mMoveInput.y >= 1.f && GetActorLocation().y >= static_cast<float>(GetWindowSize().y)))
        {
            mMoveInput.y = 0.f;
        }
    }

    void PlayerSpaceship::NormalizeInput()
    {
        NormalizeVector2(mMoveInput);
    }

    void PlayerSpaceship::ConsumeInput()
    {
        SetVelocity(mMoveInput * mSpeed);
        mMoveInput = sf::Vector2f(0.f, 0.f);
    }

    void PlayerSpaceship::DisableInvulnerability()
    {
        mInvulnerable = false;
        TimerManager::Get().ClearTimer(mInvulnerabilityTimer);
        GetSprite().setColor(sf::Color::White);
    }

    void PlayerSpaceship::UpdateInvulnerability(const float deltaTime)
    {
        if (!mInvulnerable)
        {
            return;
        }

        mInvulnerabilityFlashTime += deltaTime * mInvulnerabilityFlashDirection * 2;

        if (mInvulnerabilityFlashTime < 0.f || mInvulnerabilityFlashTime > mInvulnerabilityFlashInterval)
        {
            mInvulnerabilityFlashDirection *= -1.f;
        }

        const auto HalfTransparent = sf::Color(255, 255, 255, 128);
        const auto AlmostTransparent = sf::Color(255, 255, 255, 64);

        GetSprite().setColor(LerpColor(AlmostTransparent, HalfTransparent, mInvulnerabilityFlashTime / mInvulnerabilityFlashInterval));
    }
}
