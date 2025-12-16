#include "gameplay/GameStage.h"

#include "framework/Application.h"
#include "framework/AudioEngine.h"
#include "framework/World.h"
#include "sol/state.hpp"

namespace ly
{
	GameStage::GameStage(World* world, const sol::table& configData)
    : mWorld(world)
    , mIsFinished(false)
    , mStageName(configData["display_name"].get_or<std::string>(""))
    , mEnablePlayStartStageSFX(configData["enable_start_stage_sfx"].get_or(false))
    , mInitialSpawningDelay(configData["initial_spawning_delay"].get_or<float>(2.0))
    , mEnemiesDestroyed(0.f)
	{
	    sol::optional<sol::table> params = configData["labeled_audio_params"];
	    if (params.has_value())
	    {
	        int i = 0;
	        while (true)
	        {
	            sol::optional<sol::table> entry = params.value()[i];
	            if (!entry.has_value())
	                break;

	            sol::table& entryTable = entry.value();
	            mLabeledAudioParameters.emplace(entryTable["name"].get_or<std::string>(""), entryTable["label"].get_or<std::string>(""));

	            i++;
	        }
	    }


	}

    void GameStage::StartStage()
    {
	    if (mEnablePlayStartStageSFX)
	    {
	        sol::state& luaState = mWorld->GetApplication()->GetLuaState();
	        (void)AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["stinger_start_stage"]);
	    }

        for (auto [name, label]: mLabeledAudioParameters)
        {
            AudioEngine::SetGlobalParameterByNameWithLabel(name, label);
        }

	    onCountdown.BindEvent(GetWeakPtr(), &GameStage::PlayCountdownSFX);
	    onStart.Broadcast(this);
    }

    void GameStage::EndStage()
    {
        mIsFinished = true;
        onFinished.Broadcast();
    }

    void GameStage::PlayCountdownSFX(unsigned int remainingSeconds)
    {
	    sol::state& luaState = mWorld->GetApplication()->GetLuaState();
        (void) AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["ui_new_stage_countdown"]);
    }
}
