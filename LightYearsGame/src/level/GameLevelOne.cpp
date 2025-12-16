#include "level/GameLevelOne.h"

#include "UI/GameplayHUD.h"
#include "framework/Application.h"
#include "framework/AudioEngine.h"
#include "framework/Background.h"
#include "framework/BackgroundLayer.h"
#include "framework/MathUtility.h"
#include "gameplay/BossStage.h"
#include "gameplay/ChaosStage.h"
#include "gameplay/HexagonStage.h"
#include "gameplay/TwinBladeStage.h"
#include "gameplay/UFO_Stage.h"
#include "gameplay/VanguardStage.h"
#include "gameplay/WaitStage.h"
#include "player/Player.h"
#include "player/PlayerManager.h"
#include "player/PlayerSpaceship.h"

namespace ly
{
	GameLevelOne::GameLevelOne(Application* application, const std::string& configFile)
    : World(application, configFile, true),
      bGameOverDefeated(false)
	{
	    sol::state& luaState = GetApplication()->GetLuaState();
	    luaState["current_level"].set(luaState["level_one"]);

	    mGameStageFactories.clear();
	    mGameStageFactories["vanguard"] = [&](const sol::table& configData){ return std::make_shared<VanguardStage>(this, configData); };
	    mGameStageFactories["twin_blade"] = [&](const sol::table& configData){ return std::make_shared<TwinBladeStage>(this, configData); };
	    mGameStageFactories["hexagon"] = [&](const sol::table& configData){ return std::make_shared<HexagonStage>(this, configData); };
	    mGameStageFactories["ufo"] = [&](const sol::table& configData){ return std::make_shared<UFO_Stage>(this, configData); };
	    mGameStageFactories["chaos"] = [&](const sol::table& configData){ return std::make_shared<ChaosStage>(this, configData); };
	    mGameStageFactories["boss"] = [&](const sol::table& configData){ return std::make_shared<BossStage>(this, configData); };
	}

    void GameLevelOne::BeginPlay()
    {
	    sol::state& luaState = GetApplication()->GetLuaState();
        mGameplayHUD = SpawnHUD<GameplayHUD>(luaState["level_one"]["hud"].get<sol::table>());

        SpawnCosmetics();
        CreateNewPlayer();

        mGameplayHUD.lock()->onRestartButtonSequenceEnded.BindEvent(GetWeakPtr(), &GameLevelOne::RestartGame);
        mGameplayHUD.lock()->onQuitButtonSequenceEnded.BindEvent(GetWeakPtr(), &GameLevelOne::QuitGame);

        (void)AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"].get_or<std::string>(""));
	    (void)AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["sfx_ambience"].get_or<std::string>(""));
        (void)AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["music_gameplay"].get_or<std::string>(""));
	    (void)AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["sfx_ambience_bed_space"].get_or<std::string>(""));
    }

    void GameLevelOne::InitializeGameStages()
	{
	    sol::state& luaState = GetApplication()->GetLuaState();

	    sol::optional<sol::table> stages = luaState["level_one"]["stages"];
	    if (!stages.has_value())
	        return;

	    int i = 0;
	    while (true)
	    {
	        sol::optional<sol::table> entry = stages.value()[i];
	        if (!entry.has_value())
	            break;

	        sol::table& stageTable = entry.value();
	        if (stageTable["wait_stage"].valid())
	        {
	            AddStage(make_shared<WaitStage>(this, stageTable["wait_stage"].get_or<sol::table>(sol::lua_nil)));
	        }

	        if (auto it = mGameStageFactories.find(stageTable["stage_id"]); it != mGameStageFactories.end())
	        {
	            AddStage(it->second(stageTable["data"].get_or<sol::table>(sol::lua_nil)));
	        }

	        i++;
	    }
	}

    void GameLevelOne::SpawnCosmetics()
	{
	    sol::state& luaState = GetApplication()->GetLuaState();
	    auto background = SpawnActor<Background>(luaState["level_one"]["background"].get<sol::table>());

	    SpawnActor<BackgroundLayer>(luaState["level_one"]["background"]["layers"]["planets"].get_or<sol::table>(sol::lua_nil));
	    SpawnActor<BackgroundLayer>(luaState["level_one"]["background"]["layers"]["meteors"].get_or<sol::table>(sol::lua_nil));
	}

	void GameLevelOne::CreateNewPlayer()
	{
        if (Player* newPlayer; PlayerManager::Get().CreateNewPlayer(newPlayer))
	    {
	        mPlayerSpaceship = newPlayer->SpawnSpaceship(this);
	        mPlayerSpaceship.lock()->onDestroy.BindEvent(GetWeakPtr(), &GameLevelOne::HandleOnPlayerSpaceshipDestroyed);
	    }
	}

	void GameLevelOne::HandleOnPlayerSpaceshipDestroyed(Object* playerSpaceship)
	{
		Player* player;
		if (!PlayerManager::Get().GetPlayer(player))
		{
			return;
		}

	    if (!(mPlayerSpaceship.lock() && playerSpaceship))
	    {
	        return;
	    }

	    auto& mPlayerSpaceshipPtr = *mPlayerSpaceship.lock();
	    if (typeid(mPlayerSpaceshipPtr) != typeid(*playerSpaceship))
	    {
	        return;
	    }

	    player->AddLifeCount(-1);
		mPlayerSpaceship = player->SpawnSpaceship(this);

		if (!mPlayerSpaceship.expired())
		{
			mPlayerSpaceship.lock()->onDestroy.BindEvent(GetWeakPtr(), &GameLevelOne::HandleOnPlayerSpaceshipDestroyed);
			return;
		}

		SetGameOver();
	}

	void GameLevelOne::RestartGame() const
    {
		PlayerManager::Get().Reset();
		GetApplication()->LoadWorld<GameLevelOne>();
	}

    void GameLevelOne::SetGameOver()
	{
	    bGameOverDefeated = true;
	    bEnableSetNextStage = false;
	    SetEnablePause(false);

	    sol::state& luaState = GetApplication()->GetLuaState();
	    const bool bMusicStopped = AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"]);
	    const AudioInstance* instance = AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["stinger_on_defeated"]);

	    if (bMusicStopped && instance->isValid())
	    {
	        AudioDescription* description;
	        instance->getDescription(&description);

	        int eventLengthMs;
	        description->getLength(&eventLengthMs);

	        TimerManager::Get().SetTimer(GetWeakPtr(), &GameLevelOne::BroadcastOnGameFinishedDefeated,
                mOnFinishGameSequenceEndTimerHandle, MillisecondsToSeconds(eventLengthMs));
	    }
	    else
	    {
	        BroadcastOnGameFinishedDefeated();
	    }
	}

    void GameLevelOne::QuitGame() const
	{
	    GetApplication()->QuitApplication();
	}

    void GameLevelOne::AllGameStagesFinished()
    {
        if (bGameOverDefeated)
        {
            return;
        }

	    SetEnablePause(false);

	    sol::state& luaState = GetApplication()->GetLuaState();
        const bool bMusicStopped = AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"]);
        const AudioInstance* instance = AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["stinger_on_victory"]);

        if (bMusicStopped && instance->isValid())
        {
            AudioDescription *description;
            instance->getDescription(&description);

            int eventLengthMs;
            description->getLength(&eventLengthMs);

            TimerManager::Get().SetTimer(GetWeakPtr(), &GameLevelOne::BroadcastOnGameFinishedVictory,
                mOnFinishGameSequenceEndTimerHandle, MillisecondsToSeconds(eventLengthMs));
        }
        else
        {
            BroadcastOnGameFinishedVictory();
        }
    }

    void GameLevelOne::OnSetPaused(const bool bIsPaused)
    {
        World::OnSetPaused(bIsPaused);

	    sol::state& luaState = GetApplication()->GetLuaState();
	    (void)AudioEngine::PlayEvent(bIsPaused ?
	        luaState["assets"]["audio_events"]["ui_pause_game"].get<std::string>() :
	        luaState["assets"]["audio_events"]["ui_resume_game"].get<std::string>());
	    (void)AudioEngine::PauseAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"], bIsPaused);
	    (void)AudioEngine::PauseAllEventsInBus(luaState["assets"]["audio_buses"]["sfx_ambience"], bIsPaused);
    }

    void GameLevelOne::BroadcastOnGameFinishedVictory()
	{
	    onGameFinished.Broadcast(false);
	}

    void GameLevelOne::BroadcastOnGameFinishedDefeated()
	{
	    onGameFinished.Broadcast(true);
	}
}
