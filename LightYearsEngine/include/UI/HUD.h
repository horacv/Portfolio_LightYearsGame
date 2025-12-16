#ifndef ENGINE_HUD_H
#define ENGINE_HUD_H

#include "framework/Object.h"

#include "framework/Application.h"
#include "framework/World.h"
#include <SFML/Graphics.hpp>

namespace ly
{
    /**/
    class HUD : public Object
    {
        friend class World;

    public:
        virtual void Draw(sf::RenderWindow& window) = 0;
        bool IsInitialized() const { return mInitialized; }
        World* GetOwningWorld() const { return mOwningWorld; }
        sol::state& GetLuaState() const { return mOwningWorld->GetApplication()->GetLuaState(); }

    protected:
        explicit HUD(World* world);

        virtual void Init(const sf::RenderWindow& window) = 0;
        virtual void Tick(float deltaTime) {}
        virtual bool HandleRenderWindowEvent(const sf::Event& event) { return false; }

    private:
        bool mInitialized;
        World* mOwningWorld;
    };
}
#endif
