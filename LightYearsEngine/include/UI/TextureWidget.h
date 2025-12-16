#ifndef ENGINE_TEXTURE_WIDGET_H
#define ENGINE_TEXTURE_WIDGET_H

#include "Widget.h"

#include "sol/table.hpp"

namespace ly
{
    /**/
    class TextureWidget final : public Widget
    {
    public:
        explicit TextureWidget(HUD* ownerHUD, const sol::table& config = sol::lua_nil);

        void SetTexture(const Shared<sf::Texture>& texture);
        sf::FloatRect GetBounds() const override;

    private:
        Shared<sf::Texture> mTexture;
        sf::Sprite mSprite;

        void DrawInternal(sf::RenderWindow& window) override;
        void UpdatePosition(const sf::Vector2f& newPosition) override;
        void UpdateRotation(float newRotation) override;
    };
}
#endif
