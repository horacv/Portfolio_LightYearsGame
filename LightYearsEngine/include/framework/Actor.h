#ifndef ENGINE_ACTOR_H
#define ENGINE_ACTOR_H

#include "Object.h"

#include "Application.h"
#include "World.h"
#include "sol/state.hpp"
#include <SFML/Graphics.hpp>

class b2Body;

namespace ly
{
    class World;

    class Actor : public Object
    {
        friend class PhysicsContactListener;

    public:
        explicit Actor(World* owningWorld, const std::string& texturePath = "", bool bCenterPivot = true);

        virtual void BeginPlay();
        void Tick_Internal(float deltaTime);

        virtual void Render(sf::RenderWindow& renderWindow) const;
        void Destroy() override;

        void SetTexture(const std::string& texturePath, bool bCenterPivot = true);
        void SetTeamID(const uint8_t teamID) { mTeamID = teamID; }
        void SetEnablePhysics(bool enable);
        void SetActorLocation(const sf::Vector2f& newLocation);
        void SetActorRotation(float newRotation);
        void AddActorLocationOffset(const sf::Vector2f& offset);
        void AddActorRotationOffset(float offset);
        void SetTextureRepeated(bool bRepeated) const;

        void CenterPivot();
        virtual void ApplyDamage(const float damage) {}

        World* GetWorld() const { return mOwningWorld; }
        sf::Vector2u GetWindowSize() const;
        sf::Vector2f GetActorLocation() const;
        float GetActorRotation() const;
        sf::Vector2f GetForwardVector() const;
        sf::Vector2f GetRightVector() const;
        sf::Rect<float> GetActorGlobalBounds() const;
        sf::Sprite& GetSprite() { return mSprite; }
        uint8_t GetTeamID() const { return mTeamID; }
        static uint8_t GetNeutralTeamID() { return mNeutralTeamID; }
        sf::Vector2u GetSize() const { return mTexture->getSize(); }
        sol::state& GetLuaState() const { return mOwningWorld->GetApplication()->GetLuaState(); }

        bool IsPlaying() const { return mIsPlaying; }
        bool IsHostile(const Actor* other) const;
        bool IsActorOutOfWindowBounds(float padding = 10.f) const;

    protected:
        virtual void Tick(const float deltaTime) {}

        virtual void OnActorBeginOverlap(Actor* other) {}
        virtual void OnActorEndOverlap(Actor* other) {}

    private:
        bool mIsPlaying;

        World* mOwningWorld;

        sf::Sprite mSprite;
        Shared<sf::Texture> mTexture;

        uint8_t mTeamID;
        static const uint8_t  mNeutralTeamID;

        // PHYSICS

        bool mPhysicsEnabled;
        b2Body* mPhysicsBody;

        void InitializePhysics();
        void DeInitializePhysics();
        void UpdatePhysicsBodyTransform() const;
    };
}
#endif