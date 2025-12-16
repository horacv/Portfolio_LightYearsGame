#ifndef ENGINE_WIDGET_H
#define ENGINE_WIDGET_H

#include "framework/Object.h"

#include <SFML/Graphics.hpp>

namespace ly
{
    class HUD;

    class Widget : public Object
    {
    public:
        void Draw(sf::RenderWindow& window);

        void SetVisibility(const bool newVisibility) { mIsVisible = newVisibility; }
        bool IsVisible() const { return mIsVisible; }

        void SetWidgetPosition(const sf::Vector2f& newPosition);
        void SetWidgetRotation(float newRotation);
        sf::Vector2f GetWidgetPosition() const { return mTransform.getPosition(); }
        float GetWidgetRotation() const { return mTransform.getRotation(); }
        virtual sf::FloatRect GetBounds() const = 0;
        sf::Vector2f GetCenterPosition() const;
        const HUD* GetOwningHUD() const { return mOwningHUD; }

        virtual bool HandleRenderWindowEvent(const sf::Event& event) { return false; }

    protected:
        explicit Widget(HUD* ownerHUD);

    private:
        sf::Transformable mTransform;
        bool mIsVisible;

        HUD* mOwningHUD;

        virtual void DrawInternal(sf::RenderWindow& window) = 0;
        virtual void UpdatePosition(const sf::Vector2f& newPosition) = 0;
        virtual void UpdateRotation(float newRotation) = 0;
    };
}
#endif
