#include "UI/TextureWidget.h"

#include "framework/AssetManager.h"

namespace ly
{
    TextureWidget::TextureWidget(HUD* ownerHUD, const sol::table& config)
    : Widget(ownerHUD)
    {
        mTexture = AssetManager::Get().LoadTexture(config["texture"].get_or<std::string>(""));
        if (mTexture.get() != nullptr)
        {
            mSprite.setTexture(*mTexture.get());
        }
        SetWidgetRotation(config["rotation"].get_or<float>(0));
    }

    void TextureWidget::SetTexture(const Shared<sf::Texture>& texture)
    {
        if (mTexture)
        {
            mTexture = texture;
            mSprite.setTexture(*mTexture.get());
        }
    }

    sf::FloatRect TextureWidget::GetBounds() const
    {
        return mSprite.getGlobalBounds();
    }

    void TextureWidget::DrawInternal(sf::RenderWindow& window)
    {
        window.draw(mSprite);
    }

    void TextureWidget::UpdatePosition(const sf::Vector2f& newPosition)
    {
        mSprite.setPosition(newPosition);
    }

    void TextureWidget::UpdateRotation(const float newRotation)
    {
        mSprite.setRotation(newRotation);
    }
}
