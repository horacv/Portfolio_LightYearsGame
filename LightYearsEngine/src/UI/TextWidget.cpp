#include "UI/TextWidget.h"

#include "UI/HUD.h"
#include "framework/AssetManager.h"

namespace ly
{
    TextWidget::TextWidget(HUD* ownerHUD, const sol::table& config)
    : Widget(ownerHUD)
    {
        mFont = AssetManager::Get().LoadFont(config["font"].get_or<std::string>(""));
        if (mFont.get() != nullptr)
        {
            mText.setFont(*mFont.get());
            mText.setString(config["text"].get_or<std::string>(""));
            mText.setCharacterSize(config["character_size"].get_or(0));
        }
    }

    sf::FloatRect TextWidget::GetBounds() const
    {
        return mText.getGlobalBounds();
    }

    void TextWidget::DrawInternal(sf::RenderWindow& window)
    {
        window.draw(mText);
    }

    void TextWidget::UpdatePosition(const sf::Vector2f& newPosition)
    {
        mText.setPosition(newPosition);
    }

    void TextWidget::UpdateRotation(const float newRotation)
    {
        mText.setRotation(newRotation);
    }
}
