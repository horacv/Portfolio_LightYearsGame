#include "UI/Widget.h"

#include "UI/HUD.h"

namespace ly
{
    sf::Vector2f Widget::GetCenterPosition() const
    {
        const sf::FloatRect bounds = GetBounds();
        return {static_cast<float>(bounds.left + bounds.width * 0.5),
            static_cast<float>(bounds.top + bounds.height * 0.5)};
    }

    Widget::Widget(HUD* ownerHUD)
    : mIsVisible(true)
    , mOwningHUD(ownerHUD)
    {}

    void Widget::Draw(sf::RenderWindow& window)
    {
        if (!IsVisible()) { return; }

        DrawInternal(window);
    }

    void Widget::SetWidgetPosition(const sf::Vector2f& newPosition)
    {
        mTransform.setPosition(newPosition);
        UpdatePosition(newPosition);
    }

    void Widget::SetWidgetRotation(const float newRotation)
    {
        mTransform.setRotation(newRotation);
        UpdateRotation(newRotation);
    }
}
