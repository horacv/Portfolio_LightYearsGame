#ifndef ENGINE_BUTTON_WIDGET_H
#define ENGINE_BUTTON_WIDGET_H

#include "Widget.h"

#include "sol/table.hpp"

namespace ly
{
    class ButtonWidget final : public Widget
    {
    public:
        explicit ButtonWidget(HUD* ownerHUD, const sol::table& config = sol::lua_nil);

        bool IsButtonHovered() const { return bIsButtonHovered; }
        bool IsButtonPressed() const { return bIsButtonPressed; }

        sf::FloatRect GetBounds() const override;

        void SetText(const std::string& text);
        void SetTextSize(unsigned int charSize);

        bool HandleRenderWindowEvent(const sf::Event& event) override;

        // Signature<bIsHovered>;
        Delegate<bool> onButtonHovered;
        Delegate<> onButtonPressed;
        Delegate<> onButtonReleased;

    private:
        Shared<sf::Texture> mTexture;
        sf::Sprite mSprite;

        Shared<sf::Font> mFont;
        sf::Text mText;

        sf::Color mButtonDefaultColor;
        sf::Color mButtonHoverColor;
        sf::Color mButtonPressedColor;

        bool bIsButtonHovered;
        bool bIsButtonPressed;

        void DrawInternal(sf::RenderWindow& window) override;
        void UpdatePosition(const sf::Vector2f& newPosition) override;
        void UpdateRotation(float newRotation) override;

        void CenterText();

        void HandleButtonHovered(bool bNewHovered);
        void HandleButtonPressed();
        void HandleButtonReleased();
    };
}
#endif
