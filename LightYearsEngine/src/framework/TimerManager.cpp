#include "framework/TimerManager.h"

#include "framework/Object.h"

namespace ly
{
	unsigned int TimerHandle::mTimerKeyCounter(0);

	TimerHandle::TimerHandle()
	: mTimerKey(GetNextTimerKey())
	{}

	bool operator==(const TimerHandle& lhs, const TimerHandle& rhs)
	{
		return lhs.GetTimerKey() == rhs.GetTimerKey();
	}

	Timer::Timer(const Weak<Object>& object, const std::function<void()>& function,
	    const float duration, const bool repeat, const float initialStartDelay)
	: mListener(object, function)
	, mDuration(duration)
	, mRepeat(repeat)
	, mInitialStartDelay(initialStartDelay)
	, mCounter(0.f)
    , mIsTimerExpired(false)
    , mIsPaused(false)
	{}

	void Timer::Tick(const float deltaTime)
	{
		if (IsExpired() || mIsPaused)
		{
			return;
		}

		mCounter += deltaTime;

		if (mCounter >= mDuration + mInitialStartDelay)
		{
		    mInitialStartDelay = 0.f;
			mCounter = 0.f;
			mListener.second(); // This is the delegate broadcast

			if (!mRepeat)
			{
				SetExpired();
			}
		}
	}

	bool Timer::IsExpired() const
	{
		if (mListener.first.expired())
		{
			return true;
		}

		const auto object = mListener.first.lock();
		return mIsTimerExpired || object->IsPendingDestroy();
	}

	void Timer::SetExpired()
	{
		mIsTimerExpired = true;
	}

	Unique<TimerManager> TimerManager::mTimerManager(nullptr);

	TimerManager& TimerManager::Get()
	{
		if (!mTimerManager)
		{
			mTimerManager = Unique<TimerManager>(new TimerManager());
		}
		return *mTimerManager;
	}

    void TimerManager::SetAllTimersPauseState(const bool bPaused)
	{
	    for (auto Iter = mTimers.begin(); Iter != mTimers.end();)
	    {
	        Iter->second.SetPaused(bPaused);
	        ++Iter;
	    }
	}

	void TimerManager::ClearTimer(const TimerHandle& timerHandle)
	{
		if (!mTimers.contains(timerHandle))
		{
			return;
		}

		mTimers.find(timerHandle)->second.SetExpired();
	}

	void TimerManager::Tick(const float deltaTime)
    {
        for (auto Iter = mTimers.begin(); Iter != mTimers.end();)
        {
            if (!Iter->second.IsExpired())
            {
                Iter->second.Tick(deltaTime);
                ++Iter;
            }
            else
            {
                Iter = mTimers.erase(Iter);
            }
        }

        bool bClearPending = false;
        for (auto &[first, second]: mPendingInsertTimers)
        {
            mTimers.insert_or_assign(first, second);
            bClearPending = true;
        }
        if (bClearPending)
        {
            mPendingInsertTimers.clear();
        }
    }
}
