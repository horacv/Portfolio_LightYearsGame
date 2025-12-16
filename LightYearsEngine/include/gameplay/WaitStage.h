#ifndef ENGINE_WAIT_STAGE_H
#define ENGINE_WAIT_STAGE_H

#include "GameStage.h"

#include "framework/TimerManager.h"

namespace ly
{
    /**/
    class WaitStage final : public GameStage
    {
    public:
        explicit WaitStage(World* world, const sol::table& config = sol::lua_nil);

        void StartStage() override;
        void EndStage() override;

    private:

        TimerHandle mTimerHandle;
        float mWaitDuration;

        List<TimerHandle> mCountdownTimerHandles;
        unsigned int mCountdownSteps;

        void BroadcastCountdown();
    };
}
#endif
