#include "framework/BackgroundLayer.h"

#include "framework/AssetManager.h"
#include "framework/MathUtility.h"
#include "framework/World.h"

namespace ly
{
    BackgroundLayer::BackgroundLayer(World* owningWorld, const sol::table& config, const sf::Color& tintColor)
    : Actor(owningWorld)
    , mSpriteCount(config["max_render_instances"].get_or(2))
    , mTintColor(tintColor)
    , mMinVelocity(sf::Vector2f(config["velocity_min"]["x"].get_or<float>(0), config["velocity_min"]["y"].get_or<float>(0)))
    , mMaxVelocity(sf::Vector2f(config["velocity_max"]["x"].get_or<float>(0), config["velocity_max"]["y"].get_or<float>(0)))
    , mMinSize(config["size_min"].get_or<float>(1))
    , mMaxSize(config["size_max"].get_or<float>(1))
    {
        List<std::string> textures;
        for (const auto& entry : config["textures"].get<sol::table>())
        {
            textures.push_back(entry.second.as<std::string>());
        }

        SetTextures(textures);
        SetEnablePhysics(false);
    }

    void BackgroundLayer::Render(sf::RenderWindow& renderWindow) const
    {
        Actor::Render(renderWindow);

        for (auto iter = mSprites.begin(); iter != mSprites.end();)
        {
            renderWindow.draw(**iter);
            ++iter;
        }
    }

    void BackgroundLayer::Tick(const float deltaTime)
    {
        Actor::Tick(deltaTime);

        for (size_t i = 0; i < mSprites.size(); ++i)
        {
            mSprites[i]->move(mVelocities[i] * deltaTime);

            if (IsOutOfBoundsBottom(*mSprites[i]))
            {
                GetRandomSprite(mSprites[i]);
                SetRandomSpriteTransform(*mSprites[i], false);
                mVelocities[i] = RandomInRangeVector2f(mMinVelocity, mMaxVelocity);
            }
        }
    }

    void BackgroundLayer::SetTextures(const List<std::string>& texturePaths)
    {
        for (const std::string& texturePath : texturePaths)
        {
            mTextures.push_back(AssetManager::Get().LoadTexture(texturePath));
        }
        RefreshSprites();
    }

    void BackgroundLayer::SetSpriteCount(const unsigned int newCount)
    {
        mSpriteCount = newCount;
        RefreshSprites();
    }

    void BackgroundLayer::SetVelocities(const sf::Vector2f& minVelocity, const sf::Vector2f& maxVelocity)
    {
        mMinVelocity = minVelocity;
        mMaxVelocity = maxVelocity;

        for (auto& velocity : mVelocities)
        {
            velocity = RandomInRangeVector2f(mMinVelocity, mMaxVelocity);
        }
    }

    void BackgroundLayer::SetTintColor(const sf::Color& newColor)
    {
        mTintColor = newColor;

        for (const auto& sprite : mSprites)
        {
            sprite->setColor(mTintColor);
        }
    }

    void BackgroundLayer::SetSizes(const float minSize, const float maxSize)
    {
        mMinSize = minSize;
        mMaxSize = maxSize;

        for (auto iter = mSprites.begin(); iter != mSprites.end();)
        {
            SetRandomSpriteScale(**iter);
            ++iter;
        }
    }

    void BackgroundLayer::RefreshSprites()
    {
        mSprites.clear();
        mVelocities.clear();

        for (size_t i = 0; i < mSpriteCount; ++i)
        {
            auto newSprite = std::make_shared<sf::Sprite>();
            if (!GetRandomSprite(newSprite))
            {
                continue;
            }

            mSprites.push_back(newSprite);
            mVelocities.emplace_back(RandomInRangeVector2f(mMinVelocity, mMaxVelocity));
            SetRandomSpriteTransform(*newSprite, true);
        }
    }

    bool BackgroundLayer::GetRandomSprite(const Shared<sf::Sprite>& sprite) const
    {
        sf::Texture* texture;
        if (!GetRandomTexture(texture))
        {
            return false;
        }

        sprite->setTexture(*texture, true);
        sprite->setOrigin(sprite->getGlobalBounds().width * 0.5f, sprite->getGlobalBounds().height * 0.5f);
        sprite->setColor(mTintColor);
        return true;
    }

    bool BackgroundLayer::GetRandomTexture(sf::Texture*& texture) const
    {
        if (!mTextures.empty())
        {
            const size_t randomIndex = RandomInRange(0, static_cast<int>(mTextures.size()));
            texture = mTextures[randomIndex].get();
            return true;
        }
        return false;
    }

    void BackgroundLayer::SetRandomSpriteTransform(sf::Sprite& sprite, const bool randomY) const
    {
        SetRandomSpriteLocation(sprite, randomY);
        SetRandomSpriteRotation(sprite);
        SetRandomSpriteScale(sprite);
    }

    void BackgroundLayer::SetRandomSpriteLocation(sf::Sprite& sprite, const bool randomY) const
    {
        const sf::Vector2u windowSize = GetWorld()->GetWindowSize();
        const sf::Rect bounds = sprite.getGlobalBounds();
        const float halfSizeY = bounds.height * 0.5f;

        const float x = RandomInRange(0.f, static_cast<float>(windowSize.x));
        const float y = randomY ? RandomInRange(0.f - halfSizeY, static_cast<float>(windowSize.y) - halfSizeY) : -bounds.height;
        sprite.setPosition(x, y);
    }

    void BackgroundLayer::SetRandomSpriteRotation(sf::Sprite& sprite)
    {
        sprite.setRotation(RandomInRange(0.f, 360.f));
    }

    void BackgroundLayer::SetRandomSpriteScale(sf::Sprite& sprite) const
    {
        const float randomSize = RandomInRange(mMinSize, mMaxSize);
        sprite.setScale(sf::Vector2f(randomSize, randomSize));
    }

    bool BackgroundLayer::IsOutOfBoundsBottom(const sf::Sprite& sprite) const
    {
        const sf::Vector2u windowSize = GetWorld()->GetWindowSize();
        const sf::Rect bounds = sprite.getGlobalBounds();

        return bounds.top > static_cast<float>(windowSize.y);
    }
}
