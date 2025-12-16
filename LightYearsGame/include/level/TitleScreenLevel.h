#ifndef LY_TITLE_SCREEN_H
#define LY_TITLE_SCREEN_H

#include "framework/World.h"

namespace ly
{
    class MainMenuHUD;

    /**/
    class TitleScreenLevel final : public World
    {
    public:
        explicit TitleScreenLevel(Application* owningApplication, const std::string& configFile = "");

        void BeginPlay() override;

    private:
        Weak<MainMenuHUD> mMainMenuHUD;

        void StartGame() const;
        void QuitGame() const;
    };
}
#endif
