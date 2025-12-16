#include "level/TitleScreenLevel.h"

#include "UI/MainMenuHUD.h"
#include "config.h"
#include "framework/Application.h"
#include "framework/AudioEngine.h"
#include "framework/Background.h"
#include "level/GameLevelOne.h"

namespace ly
{
    TitleScreenLevel::TitleScreenLevel(Application* owningApplication, const std::string& configFile)
    : World(owningApplication, configFile)
    {
        sol::state& luaState = GetApplication()->GetLuaState();
        luaState["current_level"].set(luaState["title_screen"]);
    }

    void TitleScreenLevel::BeginPlay()
    {
        sol::state& luaState = GetApplication()->GetLuaState();
        auto background = SpawnActor<Background>(luaState["title_screen"]["background"].get<sol::table>());

        mMainMenuHUD = SpawnHUD<MainMenuHUD>(luaState["title_screen"]["hud"].get<sol::table>());
        if (!mMainMenuHUD.expired())
        {
            mMainMenuHUD.lock()->onStartButtonSequenceEnded.BindEvent(GetWeakPtr(), &TitleScreenLevel::StartGame);
            mMainMenuHUD.lock()->onQuitButtonSequenceEnded.BindEvent(GetWeakPtr(), &TitleScreenLevel::QuitGame);
        }

        (void)AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"]);
        (void)AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["music_title"]);
    }

    void TitleScreenLevel::StartGame() const
    {
        const sol::state& luaState = GetApplication()->GetLuaState();
        GetApplication()->LoadWorld<GameLevelOne>(GetAssetsDirectory() + luaState["config"]["level_config_files"]["level_one"].get_or<std::string>(""));
    }

    void TitleScreenLevel::QuitGame() const
    {
        GetApplication()->QuitApplication();
    }
}
