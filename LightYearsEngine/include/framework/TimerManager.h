#ifndef ENGINE_TIMER_MANAGER_H
#define ENGINE_TIMER_MANAGER_H

#include "Core.h"

namespace ly
{
	class Object;

	struct TimerHandle
	{
		TimerHandle();
		[[nodiscard]] unsigned int GetTimerKey() const { return mTimerKey; }

	private:
		unsigned int mTimerKey;
		static unsigned int mTimerKeyCounter;
		static unsigned int GetNextTimerKey() { return ++mTimerKeyCounter; }
	};

	struct TimerHandleHash
	{
		// Custom hash function to handle the TimerHandle type in Dictionaries
		size_t operator()(const TimerHandle& timerHandle) const { return timerHandle.GetTimerKey(); }
	};

	// == operator overload to handle TimerHandle type comparisons
	bool operator==(const TimerHandle& lhs, const TimerHandle& rhs);

	struct Timer
	{
		Timer(const Weak<Object>& object, const std::function<void()>& function, float duration, bool repeat = false, float initialStartDelay = 0.f);
		void Tick(float deltaTime);
		[[nodiscard]] bool IsExpired() const;
		void SetExpired();
	    void SetPaused(const bool bPaused) { mIsPaused = bPaused; }

	private:
        std::pair<Weak<Object>, std::function<void()>> mListener;
		float mDuration;
		bool mRepeat;
	    float mInitialStartDelay;
		float mCounter;
		bool mIsTimerExpired;
	    bool mIsPaused;
	};

    /**/
	class TimerManager
	{
	public:
		~TimerManager() = default;

		static TimerManager& Get();

		template<typename ClassType> // Non Const
		void SetTimer(const Weak<Object>& object, void(ClassType::*mFunction)(),
		    const TimerHandle& timerHandle, float time, bool repeat = false, float initialStartDelay = 0.f);

	    template<typename ClassType> // Const
        void SetTimer(const Weak<Object>& object, void(ClassType::*mFunction)() const,
            const TimerHandle& timerHandle, float time, bool repeat = false, float initialStartDelay = 0.f);

	    void SetAllTimersPauseState(bool bPaused);
		void ClearTimer(const TimerHandle& timerHandle);
		void Tick(float deltaTime);

	protected:
		TimerManager() = default;

	private:

		static Unique<TimerManager> mTimerManager;
		Dictionary<TimerHandle, Timer, TimerHandleHash> mTimers;
		Dictionary<TimerHandle, Timer, TimerHandleHash> mPendingInsertTimers;
	};
}

namespace ly
{
	template<typename ClassType> // Non Const
	void TimerManager::SetTimer(const Weak<Object>& object, void(ClassType::*mFunction)(),
	    const TimerHandle& timerHandle, float time, bool repeat, const float initialStartDelay)
	{
		auto newTimer = Timer(object, [=]
		{
			if (object.expired())
			{
				return;
			}

			auto objectPtr = static_cast<ClassType*>(object.lock().get());
			(objectPtr->*mFunction)();
		}, time, repeat, initialStartDelay);

        mPendingInsertTimers.insert_or_assign(timerHandle, newTimer);
	}

    template<typename ClassType> // Const
    void TimerManager::SetTimer(const Weak<Object>& object, void(ClassType::*mFunction)() const,
        const TimerHandle& timerHandle, float time, bool repeat, const float initialStartDelay)
	{
	    auto newTimer = Timer(object, [=]
        {
            if (object.expired())
            {
                return;
            }

            auto objectPtr = static_cast<ClassType*>(object.lock().get());
            (objectPtr->*mFunction)();
        }, time, repeat, initialStartDelay);

	    mPendingInsertTimers.insert_or_assign(timerHandle, newTimer);
	}
}
#endif
