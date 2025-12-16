#include "player/PlayerManager.h"

#include "framework/Application.h"
#include "player/Player.h"
#include "sol/state.hpp"

namespace ly
{
    Unique<PlayerManager> PlayerManager::mPlayerManagerInstance = nullptr;

    PlayerManager::PlayerManager()
    : mApplication(nullptr)
    , bIsInitialized(false)
    {}

    PlayerManager& PlayerManager::Get()
    {
        if (!mPlayerManagerInstance)
        {
            mPlayerManagerInstance = Unique<PlayerManager>(new PlayerManager);
        }
        return *mPlayerManagerInstance;
    }

    bool PlayerManager::CreateNewPlayer(Player*& outNewPlayer)
    {
        if (!IsInitialized()) { return false; }

        sol::state& luaState = mApplication->GetLuaState();

        mPlayers.emplace_back(luaState["player"]["default_lives"].get_or(2));
        outNewPlayer =  &mPlayers.back();
        return outNewPlayer != nullptr;
    }

    bool PlayerManager::GetPlayer(Player*& outPlayer, const int index)
    {
        if (!IsInitialized()) { return false; }

        if (index < 0 || index >= mPlayers.size())
        {
            return false;
        }
        outPlayer = &mPlayers.at(index);
        return true;
    }

    bool PlayerManager::GetPlayer(const Player*& outPlayer, const int index) const
    {
        if (!IsInitialized()) { return false; }

        if (index < 0 || index >= mPlayers.size())
        {
            return false;
        }
        outPlayer = &mPlayers.at(index);
        return true;
    }

    void PlayerManager::Reset()
    {
        if (!IsInitialized()) { return; }

        mPlayers.clear();
    }

    void PlayerManager::Initialize(Application* application, const std::string& configFile)
    {
        if (mApplication != nullptr)
            return;
        if (application == nullptr)
            return;

        if (sol::state& luaState = application->GetLuaState(); luaState.load_file(configFile).valid())
        {
            luaState.script_file(configFile);
        }

        mApplication = application;
        bIsInitialized = true;
    }
}
