#ifndef LY_UFO_STAGE_H
#define LY_UFO_STAGE_H

#include "gameplay/GameStage.h"

#include <SFML/Graphics.hpp>
#include "framework/TimerManager.h"

namespace ly
{
    /**/
    class UFO_Stage final : public GameStage
    {
    public:
        explicit UFO_Stage(World* world, const sol::table& configData = sol::lua_nil);

    private:
        float mSpawnInterval;
        int mMaxSpawnAmount;
        int mCurrentSpawnCount;
        float mUFO_Speed;

        TimerHandle mTimer;

        sf::Vector2f GetRandomSpawnLocation() const;

        void SpawnUFO();
        void StartStage() override;
        void EndStage() override;

        void OnEnemyDestroyed(Object* Enemy) override;
    };
}
#endif
