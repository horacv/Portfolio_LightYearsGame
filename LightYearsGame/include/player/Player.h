#ifndef PLAYER_H
#define PLAYER_H

#include "framework/Object.h"

namespace ly
{
    class PlayerSpaceship;
    class World;

    /**/
    class Player final : public Object
    {
    public:

        explicit Player(unsigned int initLives = 3);

        Weak<PlayerSpaceship> SpawnSpaceship(World* world);
        const Weak<PlayerSpaceship>& GetCurrentPlayerSpaceship() const { return mCurrentPlayerSpaceship; }

        void SetPlayerLives(const unsigned int lives) { mPlayerLives = lives; }
        unsigned int GetLifeCount() const { return mPlayerLives; }

        void AddLifeCount(unsigned int amount);
        void AddScore(unsigned int amount);
        unsigned int GetScore() const { return mPlayerScore; }

        // uint: New Life Count
        Delegate<unsigned int> onLifeChanged;
        // uint: New Score Count
        Delegate<unsigned int> onScoreChanged;
        // sig()
        Delegate<> onLifeExhausted;
        // sig()
        Delegate<> onNewPlayerSpaceshipSpawned;

    private:
        unsigned int mPlayerLives;
        unsigned int mPlayerScore;
        Weak<PlayerSpaceship> mCurrentPlayerSpaceship;
    };
}

#endif
