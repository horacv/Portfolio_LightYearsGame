#ifndef LY_HEXAGON_STAGE_H
#define LY_HEXAGON_STAGE_H

#include "gameplay/GameStage.h"

#include <SFML/Graphics.hpp>
#include "framework/TimerManager.h"

namespace ly
{
    /**/
    class HexagonStage final : public GameStage
    {
    public:
        explicit HexagonStage(World* world, const sol::table& configData = sol::lua_nil);

    private:
        float mSpawnInterval;
        float mSideSpawnOffset;
        int mSpawnGroupAmount;
        int mSpawnGroupCount;
        unsigned int mEnemiesPerGroup;

        sf::Vector2f mCenterSpawnLocation;
        sf::Vector2f mLeftSpawnLocation;
        sf::Vector2f mRightSpawnLocation;

        TimerHandle mSpawnTimer;

        void StartStage() override;
        void SpawnHexagon();
        void EndStage() override;

        void OnEnemyDestroyed(Object* Enemy) override;
    };
}
#endif
