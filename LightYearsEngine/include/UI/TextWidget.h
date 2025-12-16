#ifndef ENGINE_TEXT_WIDGET_H
#define ENGINE_TEXT_WIDGET_H

#include "Widget.h"

#include "sol/table.hpp"

namespace ly
{
    /**/
    class TextWidget final : public Widget
    {
    public:
        explicit TextWidget(HUD* ownerHUD, const sol::table& config = sol::lua_nil);

        void SetText(const std::string& text) { mText.setString(text); }
        void SetCharacterSize(const unsigned int charSize) { mText.setCharacterSize(charSize); }
        sf::FloatRect GetBounds() const override;

    private:
        Shared<sf::Font> mFont;
        sf::Text mText;

        void DrawInternal(sf::RenderWindow& window) override;
        void UpdatePosition(const sf::Vector2f& newPosition) override;
        void UpdateRotation(float newRotation) override;
    };
}

#endif

