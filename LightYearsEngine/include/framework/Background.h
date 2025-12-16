#ifndef ENGINE_BACKGROUND_H
#define ENGINE_BACKGROUND_H

#include "Actor.h"

namespace ly
{
    /**/
    class Background final : public Actor
    {
    public:
        explicit Background(World* owningWorld, const sol::table& config = sol::lua_nil);

        void Tick(float deltaTime) override;

    private:
        sf::Vector2f mVelocity;
        float mLeftShift;
        float mTopShift;
    };
}
#endif
