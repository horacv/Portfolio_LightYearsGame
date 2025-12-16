#ifndef ENGINE_BACKGROUND_LAYER_H
#define ENGINE_BACKGROUND_LAYER_H

#define BACKGROUND_LAYER_DEFAULT_TINT_COLOR sf::Color{180, 180, 200, 255}

#include "Actor.h"

namespace ly
{
    /**/
    class BackgroundLayer final : public Actor
    {
    public:
        explicit BackgroundLayer(
            World* owningWorld,
            const sol::table& config = sol::lua_nil,
            const sf::Color& tintColor = BACKGROUND_LAYER_DEFAULT_TINT_COLOR);

        void Render(sf::RenderWindow& renderWindow) const override;
        void Tick(float deltaTime) override;

        void SetTextures(const List<std::string>& texturePaths);
        void SetSpriteCount(unsigned int newCount);
        void SetVelocities(const sf::Vector2f& minVelocity, const sf::Vector2f& maxVelocity);
        void SetTintColor(const sf::Color& newColor);
        void SetSizes(float minSize, float maxSize);

    private:
        unsigned int mSpriteCount;

        sf::Color mTintColor;

        List<Shared<sf::Texture>> mTextures;
        List<Shared<sf::Sprite>> mSprites;

        List<sf::Vector2f> mVelocities;
        sf::Vector2f mMinVelocity;
        sf::Vector2f mMaxVelocity;

        float mMinSize;
        float mMaxSize;

        void RefreshSprites();

        bool GetRandomSprite(const Shared<sf::Sprite>& sprite) const;
        bool GetRandomTexture(sf::Texture*& texture) const;
        void SetRandomSpriteTransform(sf::Sprite& sprite, bool randomY = false) const;
        void SetRandomSpriteLocation(sf::Sprite &sprite, bool randomY) const;
        static void SetRandomSpriteRotation(sf::Sprite& sprite);
        void SetRandomSpriteScale(sf::Sprite& sprite) const;

        bool IsOutOfBoundsBottom(const sf::Sprite& sprite) const;
    };
}
#endif
