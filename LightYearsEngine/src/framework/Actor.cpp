#include "framework/Actor.h"

#include "framework/AssetManager.h"
#include "framework/MathUtility.h"
#include "framework/Physics.h"
#include "framework/World.h"
#include <box2d/box2d.h>

namespace ly
{
    const uint8_t Actor::mNeutralTeamID = 255;

    Actor::Actor(World* owningWorld, const std::string& texturePath, const bool bCenterPivot)
    : mIsPlaying(false)
    , mOwningWorld(owningWorld)
    , mTeamID(GetNeutralTeamID())
    , mPhysicsEnabled(false)
    , mPhysicsBody(nullptr)
    {
        SetTexture(texturePath, bCenterPivot);
    }

    void Actor::BeginPlay()
    {
        if (!mIsPlaying)
        {
            mIsPlaying = true;
        }
    }

    void Actor::Tick_Internal(const float deltaTime)
    {
        if (IsPendingDestroy())
        {
            return;
        }

        Tick(deltaTime);
    }

    void Actor::Render(sf::RenderWindow& renderWindow) const
    {
        if (IsPendingDestroy())
        {
            return;
        }
        renderWindow.draw(mSprite);
    }

    void Actor::Destroy()
    {
        DeInitializePhysics();
        Object::Destroy();
    }

    void Actor::SetTexture(const std::string& texturePath, const bool bCenterPivot)
    {
        if (texturePath.empty())
        {
            return;
        }

        mTexture = AssetManager::Get().LoadTexture(texturePath);

        if (!mTexture)
        {
            return;
        }

        const int textureWidth = static_cast<int>(mTexture->getSize().x);
        const int textureHeight = static_cast<int>(mTexture->getSize().y);

        mSprite.setTexture(*mTexture);
        mSprite.setTextureRect(sf::IntRect(sf::Vector2i(), sf::Vector2i(textureWidth, textureHeight)));

        if (bCenterPivot)
        {
            CenterPivot();
        }
    }

    void Actor::SetEnablePhysics(const bool enable)
    {
        mPhysicsEnabled = enable;
        if (mPhysicsEnabled)
        {
            InitializePhysics();
        }
        else
        {
            DeInitializePhysics();
        }
    }

    void Actor::SetActorLocation(const sf::Vector2f &newLocation)
    {
        mSprite.setPosition(newLocation);
        UpdatePhysicsBodyTransform();
    }

    void Actor::SetActorRotation(const float newRotation)
    {
        mSprite.setRotation(newRotation);
        UpdatePhysicsBodyTransform();
    }

    void Actor::AddActorLocationOffset(const sf::Vector2f &offset)
    {
        SetActorLocation(GetActorLocation() + offset);
    }

    void Actor::AddActorRotationOffset(const float offset)
    {
        SetActorRotation(GetActorRotation() + offset);
    }

    void Actor::SetTextureRepeated(const bool bRepeated) const
    {
        mTexture->setRepeated(bRepeated);
    }

    void Actor::CenterPivot()
    {
        const sf::Rect<float> rectangle = mSprite.getGlobalBounds();
        mSprite.setOrigin(rectangle.width * 0.5f, rectangle.height * 0.5f);
    }

    sf::Vector2u Actor::GetWindowSize() const
    {
        return mOwningWorld->GetWindowSize();
    }

    sf::Vector2f Actor::GetActorLocation() const
    {
        return mSprite.getPosition();
    }

    float Actor::GetActorRotation() const
    {
        return mSprite.getRotation();
    }

    sf::Vector2f Actor::GetForwardVector() const
    {
        return RotationToVector(GetActorRotation());
    }

    sf::Vector2f Actor::GetRightVector() const
    {
        return RotationToVector(GetActorRotation() + 90.f);
    }

    sf::Rect<float> Actor::GetActorGlobalBounds() const
    {
        return mSprite.getGlobalBounds();
    }

    bool Actor::IsHostile(const Actor* other) const
    {
        if (!other)
        {
            return false;
        }

        if (other->GetTeamID() == GetTeamID() || other->GetTeamID() == GetNeutralTeamID())
        {
            return false;
        }

        return true;
    }

    bool Actor::IsActorOutOfWindowBounds(const float padding) const
    {
        const sf::Vector2u windowSize = mOwningWorld->GetWindowSize();

        const sf::Vector2f actorLocation = GetActorLocation();
        const float actorHalfWidth = mSprite.getGlobalBounds().width * 0.5f;
        const float actorHalfHeight = mSprite.getGlobalBounds().height * 0.5f;

        if (actorLocation.x + actorHalfWidth + padding < 0)
            return true;
        if (actorLocation.x - actorHalfWidth - padding > static_cast<float>(windowSize.x))
            return true;
        if (actorLocation.y + actorHalfHeight + padding < 0)
            return true;
        if (actorLocation.y - actorHalfHeight - padding > static_cast<float>(windowSize.y))
            return true;

        return false;
    }


    // PHYSICS

    void Actor::InitializePhysics()
    {
        if (!mPhysicsBody)
        {
            mPhysicsBody = Physics::Get().AddListener(this);
        }
    }

    void Actor::DeInitializePhysics()
    {
        if (mPhysicsBody)
        {
            Physics::Get().RemoveListener(mPhysicsBody);
            mPhysicsBody->GetUserData().pointer = reinterpret_cast<uintptr_t>(nullptr);
            mPhysicsBody = nullptr;
        }
    }
    void Actor::UpdatePhysicsBodyTransform() const
    {
        if (mPhysicsBody && mPhysicsEnabled)
        {
            const float physicsScale = Physics::Get().GetPhysicsScale();
            const b2Vec2 location(GetActorLocation().x * physicsScale, GetActorLocation().y * physicsScale);

            mPhysicsBody->SetTransform(location, DegreeToRadians(GetActorRotation()));
        }
    }
}

