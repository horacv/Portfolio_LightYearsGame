#include "framework/Background.h"

#include "framework/World.h"

namespace ly
{
    Background::Background(World* owningWorld, const sol::table& config)
    : Actor(owningWorld, config["texture"].get_or<std::string>(""), config["center_pivot"].get_or(false))
    , mVelocity(sf::Vector2f(config["velocity"]["x"].get_or<float>(0), config["velocity"]["y"].get_or<float>(-50)))
    , mLeftShift(config["left_shift"].get_or<float>(0))
    , mTopShift(config["top_shift"].get_or<float>(0))
    {
        const sf::Vector2u windowSize = owningWorld->GetWindowSize();
        GetSprite().setTextureRect(sf::IntRect(sf::Vector2i(0,0),
            sf::Vector2i(static_cast<int>(windowSize.x), static_cast<int>(windowSize.y))));
        SetTextureRepeated(true);
        SetEnablePhysics(false);
    }

    void Background::Tick(const float deltaTime)
    {
        Actor::Tick(deltaTime);

        mLeftShift += mVelocity.x * deltaTime;
        mTopShift += mVelocity.y * deltaTime;

        sf::IntRect currentRect = GetSprite().getTextureRect();
        currentRect.left = static_cast<int>(mLeftShift);
        currentRect.top = static_cast<int>(mTopShift);

        GetSprite().setTextureRect(currentRect);
    }
}
