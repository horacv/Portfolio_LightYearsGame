#ifndef LY_BOSS_STAGE_H
#define LY_BOSS_STAGE_H

#include "framework/TimerManager.h"
#include "gameplay/GameStage.h"

namespace ly
{
    class Actor;

    /**/
    class BossStage final : public GameStage
    {
    public:
        explicit BossStage(World* world, const sol::table& configData = sol::lua_nil);

    private:
        TimerHandle mSpawnBossTimer;

        void StartStage() override;
        void OnBossDestroyed(Object* boss);

        void SpawnBoss();
    };
}
#endif
