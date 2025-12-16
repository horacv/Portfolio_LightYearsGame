#ifndef ENGINE_GAUGE_H
#define ENGINE_GAUGE_H

#include "Widget.h"

#include "sol/table.hpp"

namespace ly
{
    class Gauge final : public Widget
    {
    public:
        explicit Gauge(HUD* ownerHUD, const sol::table& config = sol::lua_nil);

        void SetValue(float value, float maxValue);
        void SetFillColor(const sf::Color& color);
        void SetBackgroundColor(const sf::Color& color);
        sf::FloatRect GetBounds() const override;

    private:
        float mNormalizedValue;
        Shared<sf::Font> mFont;
        sf::Text mText;
        sf::RectangleShape mFill;
        sf::RectangleShape mBackground;
        sf::Color mFillColor;
        sf::Color mBackgroundColor;

        void DrawInternal(sf::RenderWindow& window) override;
        void UpdatePosition(const sf::Vector2f& newPosition) override;
        void UpdateRotation(float newRotation) override;

        void CenterText();
    };
}
#endif
