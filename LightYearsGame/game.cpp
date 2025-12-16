#include "game.h"

#include "config.h"
#include "level/GameLevelOne.h"
#include "level/TitleScreenLevel.h"
#include "player/PlayerManager.h"

// Entry point application override
ly::Application* GetApplication() { return new ly::Game; }

namespace ly
{
    constexpr std::string_view CONFIG_FILE = "config.lua";
    const Dictionary<std::string, std::function<void(Game* game)>> levels = {
        {"title_screen", [](Game* game){ game->LoadWorld<TitleScreenLevel>(GetAssetsDirectory() + game->GetLuaState()["config"]["level_config_files"]["title_screen"].get_or<std::string>("")); }},
        {"level_one", [](Game* game){ game->LoadWorld<GameLevelOne>(GetAssetsDirectory() + game->GetLuaState()["config"]["level_config_files"]["level_one"].get_or<std::string>("")); }}
    };

    Game::Game() : Application(GetScriptsDirectory() + CONFIG_FILE.data(), GetAssetsDirectory())
    {
        InitializeGameLevel();
        PlayerManager::Get().Initialize(this, GetAssetsDirectory() + GetLuaState()["config"]["player_config_file"].get_or<std::string>(""));
    }

    void Game::InitializeGameLevel()
    {
        sol::state& luaState = GetLuaState();
        const auto defaultLevel = luaState["config"]["default_level"].get_or<string>("title_screen");

        if (const auto levelsIt = levels.find(defaultLevel); levelsIt != levels.end())
            levelsIt->second(this);
        else
            LoadWorld<TitleScreenLevel>();
    }
}
