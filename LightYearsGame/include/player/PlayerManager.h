#ifndef LY_PLAYER_MANAGER_H
#define LY_PLAYER_MANAGER_H

#include "framework/Object.h"

namespace ly
{
    class Player;
    class Application;

    class PlayerManager
    {
        friend class Application;

    protected:
        PlayerManager();

    public:
        static PlayerManager& Get();

        bool CreateNewPlayer(Player*& outNewPlayer);
        bool GetPlayer(Player*& outPlayer, int index = 0);
        bool GetPlayer(const Player*& outPlayer, int index = 0) const;
        void Reset();

        void Initialize(Application* application, const std::string& configFile = "");
        [[nodiscard]] bool IsInitialized() const { return bIsInitialized; }

    private:
        static Unique<PlayerManager> mPlayerManagerInstance;
        List<Player> mPlayers;
        Application* mApplication;
        bool bIsInitialized;
    };
}
#endif
