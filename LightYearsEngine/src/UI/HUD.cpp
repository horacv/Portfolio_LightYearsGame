#include "UI/HUD.h"

namespace ly
{
    HUD::HUD(World* world)
    : mInitialized(false)
    , mOwningWorld(world)
    {}

    void HUD::Init(const sf::RenderWindow& window)
    {
        if (IsInitialized()) { return; }

        mInitialized = true;
    }
}
