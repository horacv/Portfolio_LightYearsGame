#ifndef ENGINE_GAME_STAGE_H
#define ENGINE_GAME_STAGE_H

#include "framework/Object.h"

#include "framework/Delegate.h"
#include "sol/table.hpp"

namespace ly
{
    class World;
	class GameStage : public Object
	{
	    friend class World;

	public:
		explicit GameStage(World* world, const sol::table& configData = sol::lua_nil);

		World* GetWorld() const { return mWorld; }
		bool IsFinished() const { return mIsFinished; }
	    const std::string& GetStageName() const { return mStageName; }
        float GetInitialSpawnDelay() const { return mInitialSpawningDelay; }
	    unsigned int GetEnemiesDestroyedCount() const { return mEnemiesDestroyed; }

	    // Sig()
	    Delegate<GameStage*> onStart;
	    // Sig()
		Delegate<> onFinished;
	    // Sig<Countdown Number>
	    Delegate<unsigned int> onCountdown;

	protected:
	    virtual void StartStage();
	    virtual void EndStage();
	    virtual void Tick(float deltaTime) {}

	    void PlayCountdownSFX(unsigned int remainingSeconds);

	    virtual void OnEnemyDestroyed(Object* Enemy) { ++mEnemiesDestroyed; }

	private:
		World* mWorld;
		bool mIsFinished;
	    std::string mStageName;
	    bool mEnablePlayStartStageSFX;
	    float mInitialSpawningDelay;
	    unsigned int mEnemiesDestroyed;
	    Dictionary<std::string, std::string> mLabeledAudioParameters;
	};
}

#endif
