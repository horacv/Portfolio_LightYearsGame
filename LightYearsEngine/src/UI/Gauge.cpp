#include "UI/Gauge.h"

#include "UI/HUD.h"
#include "framework/AssetManager.h"

namespace ly
{
    Gauge::Gauge(HUD* ownerHUD, const sol::table& config)
    : Widget(ownerHUD)
    , mNormalizedValue(std::clamp(config["init_value_normalized"].get_or<float>(1.0), 0.0f, 1.0f))
    , mFill(sf::Vector2f(config["size"]["x"].get_or<float>(0.0), config["size"]["y"].get_or<float>(0.0)))
    , mBackground(mFill.getSize())
    , mFillColor(sf::Color(config["color_fill"]["r"].get_or(0), config["color_fill"]["g"].get_or(0),
        config["color_fill"]["b"].get_or(0), config["color_fill"]["a"].get_or(0)))
    , mBackgroundColor(sf::Color(config["color_background"]["r"].get_or(0), config["color_background"]["g"].get_or(0),
        config["color_background"]["b"].get_or(0), config["color_background"]["a"].get_or(0)))
    {
        mFont = AssetManager::Get().LoadFont(config["font"].get_or<std::string>(""));
        if (mFont.get() != nullptr)
        {
            mText.setFont(*mFont.get());
            mText.setCharacterSize(config["character_size"].get_or(1));
        }
        SetBackgroundColor(mBackgroundColor);
    }

    void Gauge::SetValue(const float value, const float maxValue)
    {
        if (maxValue == 0.0f || value > maxValue) { return; }

        mNormalizedValue = std::clamp(value / maxValue, 0.0f, 1.0f);
        mText.setString(std::to_string(static_cast<int>(value)) + "/" + std::to_string(static_cast<int>(maxValue)));

        const sf::Vector2f GaugeSize = mBackground.getSize();
        mFill.setSize(sf::Vector2f(GaugeSize.x * mNormalizedValue, GaugeSize.y));

        const sf::Color newColor = mNormalizedValue > 0.3f ? sf::Color::Green : sf::Color::Red;
        mFill.setFillColor(newColor);

        CenterText();
    }

    void Gauge::SetFillColor(const sf::Color& color)
    {
        mFill.setFillColor(color);
        mFillColor = color;
    }

    void Gauge::SetBackgroundColor(const sf::Color& color)
    {
        mBackground.setFillColor(color);
        mBackgroundColor = color;
    }

    sf::FloatRect Gauge::GetBounds() const
    {
        return mBackground.getGlobalBounds();
    }

    void Gauge::DrawInternal(sf::RenderWindow& window)
    {
        window.draw(mBackground);
        window.draw(mFill);
        window.draw(mText);
    }

    void Gauge::UpdatePosition(const sf::Vector2f& newPosition)
    {
        mFill.setPosition(newPosition);
        mBackground.setPosition(newPosition);
        CenterText();
    }

    void Gauge::UpdateRotation(const float newRotation)
    {
        mText.setRotation(newRotation);
        mFill.setRotation(newRotation);
        mBackground.setRotation(newRotation);
    }

    void Gauge::CenterText()
    {
        const sf::Vector2f widgetCenter = GetCenterPosition();
        const sf::FloatRect textBounds = mText.getGlobalBounds();
        mText.setPosition(widgetCenter - sf::Vector2f(textBounds.width * 0.5f, textBounds.height));
    }
}
