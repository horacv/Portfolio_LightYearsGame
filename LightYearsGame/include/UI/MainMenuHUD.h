#ifndef LY_MAIN_MENU_HUD_H
#define LY_MAIN_MENU_HUD_H

#include "UI/HUD.h"

#include "UI/ButtonWidget.h"
#include "UI/TextWidget.h"
#include "framework/TimerManager.h"

namespace ly
{
    /**/
    class MainMenuHUD final : public HUD
    {
    public:
        explicit MainMenuHUD(World* world, const sol::table& config = sol::lua_nil);

        Delegate<> onStartButtonSequenceEnded;
        Delegate<> onQuitButtonSequenceEnded;

    private:
        TextWidget mTitleText;
        ButtonWidget mStartButton;
        ButtonWidget mQuitButton;

        TimerHandle mStartGameTimerHandle;
        TimerHandle mQuitGameTimerHandle;

        void Init(const sf::RenderWindow& window) override;

        void Draw(sf::RenderWindow& window) override;
        bool HandleRenderWindowEvent(const sf::Event &event) override;

        void HandleStartButtonClicked();
        void HandleQuitButtonClicked();
        void HandleOnButtonHovered(bool bHovered) const;

        void BroadcastStartGame();
        void BroadcastQuitGame();
    };
}
#endif
