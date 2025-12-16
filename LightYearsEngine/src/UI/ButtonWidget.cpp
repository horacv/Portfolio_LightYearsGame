#include "UI/ButtonWidget.h"

#include "UI/HUD.h"
#include "framework/AssetManager.h"

namespace ly
{
    ButtonWidget::ButtonWidget(HUD* ownerHUD, const sol::table& config)
    : Widget(ownerHUD)
    , mButtonDefaultColor(sf::Color(config["color_unhovered"]["r"].get_or(0), config["color_unhovered"]["g"].get_or(0),
        config["color_unhovered"]["b"].get_or(0), config["color_unhovered"]["a"].get_or(0)))
    , mButtonHoverColor(sf::Color(config["color_hovered"]["r"].get_or(0), config["color_hovered"]["g"].get_or(0),
        config["color_hovered"]["b"].get_or(0), config["color_hovered"]["a"].get_or(0)))
    , mButtonPressedColor(sf::Color(config["color_pressed"]["r"].get_or(0), config["color_pressed"]["g"].get_or(0),
        config["color_pressed"]["b"].get_or(0), config["color_pressed"]["a"].get_or(0)))
    , bIsButtonHovered(false)
    , bIsButtonPressed(false)
    {
        mTexture = AssetManager::Get().LoadTexture(config["texture"].get_or<std::string>(""));
        if (mTexture.get() != nullptr)
        {
           mSprite.setTexture(*mTexture);
        }

        mFont = AssetManager::Get().LoadFont(config["font"].get_or<std::string>(""));
        if (mFont.get() != nullptr)
        {
            mText.setString(config["text"].get_or<std::string>("None"));
            mText.setFont(*mFont.get());
            mText.setCharacterSize(config["character_size"].get_or(20));
        }

        mSprite.setColor(mButtonDefaultColor);
    }

    sf::FloatRect ButtonWidget::GetBounds() const
    {
        return mSprite.getGlobalBounds();
    }

    void ButtonWidget::SetText(const std::string &text)
    {
        mText.setString(text);
        CenterText();
    }

    void ButtonWidget::SetTextSize(const unsigned int charSize)
    {
        mText.setCharacterSize(charSize);
        CenterText();
    }

    bool ButtonWidget::HandleRenderWindowEvent(const sf::Event& event)
    {
        if (!IsVisible())
        {
            return false;
        }

        bool bHandled = false;
        const sf::FloatRect buttonBound = mSprite.getGlobalBounds();

        if (event.type == sf::Event::MouseButtonPressed && sf::Mouse::isButtonPressed(sf::Mouse::Left))
        {
            const auto mouseButtonPositionX = static_cast<float>(event.mouseButton.x);
            const auto mouseButtonPositionY = static_cast<float>(event.mouseButton.y);

            if (buttonBound.contains(mouseButtonPositionX, mouseButtonPositionY) && !bIsButtonPressed)
            {
                HandleButtonPressed();
                bHandled = true;
            }
        }
        if (event.type == sf::Event::MouseButtonReleased && !sf::Mouse::isButtonPressed(sf::Mouse::Left) && bIsButtonPressed)
        {
            HandleButtonReleased();
            bHandled = true;
        }
        if (event.type == sf::Event::MouseMoved)
        {
            const auto mousePositionX = static_cast<float>(event.mouseMove.x);
            const auto mousePositionY = static_cast<float>(event.mouseMove.y);

            if (buttonBound.contains(mousePositionX, mousePositionY) && !bIsButtonPressed && !bIsButtonHovered)
            {
                HandleButtonHovered(true);
                bHandled = true;
            }
            else if (!buttonBound.contains(mousePositionX, mousePositionY) && bIsButtonHovered)
            {
                HandleButtonHovered(false);
                bHandled = true;
            }
        }

        return bHandled || Widget::HandleRenderWindowEvent(event);
    }

    void ButtonWidget::DrawInternal(sf::RenderWindow& window)
    {
        window.draw(mSprite);
        window.draw(mText);
    }

    void ButtonWidget::UpdatePosition(const sf::Vector2f& newPosition)
    {
        mSprite.setPosition(newPosition);
        CenterText();
    }

    void ButtonWidget::UpdateRotation(const float newRotation)
    {
        mSprite.setRotation(newRotation);
        mText.setRotation(newRotation);
    }

    void ButtonWidget::CenterText()
    {
        const sf::Vector2f widgetCenter = GetCenterPosition();
        const sf::FloatRect textBounds = mText.getGlobalBounds();
        mText.setPosition(widgetCenter - sf::Vector2f(textBounds.width * 0.5f, textBounds.height));
    }

    void ButtonWidget::HandleButtonPressed()
    {
        bIsButtonPressed = true;
        mSprite.setColor(mButtonPressedColor);
        onButtonPressed.Broadcast();
    }

    void ButtonWidget::HandleButtonReleased()
    {
        bIsButtonPressed = false;
        mSprite.setColor(mButtonDefaultColor);
        onButtonReleased.Broadcast();
    }

    void ButtonWidget::HandleButtonHovered(const bool bNewHovered)
    {
        bIsButtonHovered = bNewHovered;

        if (!bIsButtonPressed)
        {
            mSprite.setColor(bIsButtonHovered ? mButtonHoverColor : mButtonDefaultColor);
        }

        onButtonHovered.Broadcast(bIsButtonHovered);
    }
}
