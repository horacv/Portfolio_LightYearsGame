#include "player/Player.h"

#include "framework/World.h"
#include "player/PlayerSpaceship.h"

namespace ly
{
    Player::Player(const unsigned int initLives)
    : mPlayerLives(initLives)
    , mPlayerScore(0)
    {}

    Weak<PlayerSpaceship> Player::SpawnSpaceship(World* world)
    {
        if (mPlayerLives > 0 && world)
        {
            sol::state& luaState = world->GetApplication()->GetLuaState();
            mCurrentPlayerSpaceship = world->SpawnActor<PlayerSpaceship>(luaState["player"]);

            const sf::Vector2u windowSize = world->GetWindowSize();
            const auto spawnLocation = sf::Vector2f(
                static_cast<float>(windowSize.x) * luaState["player"]["spawn_location_width_normalized"].get_or<float>(0),
                static_cast<float>(windowSize.y) * luaState["player"]["spawn_location_height_normalized"].get_or<float>(0));

            mCurrentPlayerSpaceship.lock()->SetActorLocation(spawnLocation);

            onNewPlayerSpaceshipSpawned.Broadcast();
            return mCurrentPlayerSpaceship;
        }

        onLifeExhausted.Broadcast();
        return {};
    }

    void Player::AddLifeCount(const unsigned int amount)
    {
        if (amount <= 0)
        {
            return;
        }

        mPlayerLives += amount;
        onLifeChanged.Broadcast(mPlayerLives);
    }

    void Player::AddScore(const unsigned int amount)
    {
        if (amount <= 0)
        {
            return;
        }

        mPlayerScore += amount;
        onScoreChanged.Broadcast(mPlayerScore);
    }

}
