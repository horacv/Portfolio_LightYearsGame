#include "gameplay/WaitStage.h"

namespace ly
{
    WaitStage::WaitStage(World* world, const sol::table& config)
    : GameStage(world, config)
    , mWaitDuration(config["wait_time_sec"].get_or<float>(5.0))
    , mCountdownSteps(config["countdown_steps"].get_or(3))
    {}

    void WaitStage::StartStage()
    {
        TimerManager& timerManager = TimerManager::Get();
        timerManager.SetTimer(GetWeakPtr(), &WaitStage::EndStage, mTimerHandle , mWaitDuration);

        if (mCountdownSteps > mWaitDuration)
            mCountdownSteps += mWaitDuration - mCountdownSteps;

        unsigned int counter = mCountdownSteps;
        for (unsigned int i = 0; i < mCountdownSteps; ++i)
        {
            TimerHandle newTimerHandle;
            timerManager.SetTimer(GetWeakPtr(), &WaitStage::BroadcastCountdown, newTimerHandle, mWaitDuration - counter);
            mCountdownTimerHandles.emplace_back(newTimerHandle);
            counter--;
        }

        GameStage::StartStage();
    }

    void WaitStage::EndStage()
    {
        TimerManager::Get().ClearTimer(mTimerHandle);
        GameStage::EndStage();
    }

    void WaitStage::BroadcastCountdown()
    {
        onCountdown.Broadcast(mCountdownSteps);
        mCountdownSteps--;
    }
}
