#ifndef LY_GAMEPLAY_HUD_H
#define LY_GAMEPLAY_HUD_H

#include "UI/HUD.h"

#include "UI/ButtonWidget.h"
#include "UI/Gauge.h"
#include "UI/TextWidget.h"
#include "UI/TextureWidget.h"
#include "framework/TimerManager.h"

namespace ly
{
    class GameStage;
    class World;
    /**/
    class GameplayHUD final : public HUD
    {
    public:
        explicit GameplayHUD(World* world, const sol::table& config = sol::lua_nil);

        Delegate<> onRestartButtonSequenceEnded;
        Delegate<> onQuitButtonSequenceEnded;

    private:
        TextWidget mFramerateWidget;
        Gauge mPlayerHealthGauge;
        TextureWidget mPlayerLifeIcon;
        TextWidget mPlayerLifeCountText;
        TextureWidget mPlayerScoreIcon;
        TextWidget mPlayerScoreText;

        TextWidget mWinLoseText;
        TextWidget mFinalScoreText;
        ButtonWidget mRestartButton;
        ButtonWidget mQuitButton;

        TextWidget mGameStageText;

        sf::Color mPlayerHealthyColor;
        sf::Color mPlayerHealthCriticalColor;
        float mDamagedColorThreshold;

        float mWidgetPadding = 10.f;

        TimerHandle mGameStageTextTimerHandle;
        TimerHandle mRestartGameTimerHandle;
        TimerHandle mQuitGameTimerHandle;

        void Init(const sf::RenderWindow& window) override;
        void Draw(sf::RenderWindow& window) override;
        void Tick(float deltaTime) override;

        void RefreshPlayerHealthWidgets();

        bool HandleRenderWindowEvent(const sf::Event& event) override;

        void OnRestartButtonClicked();
        void OnQuitButtonClicked();
        void HandleOnButtonHovered(bool bHovered);

        void BroadcastRestartGame();
        void BroadcastQuitGame();

        void HandleOnPlayerHealthChanged(float delta, float newHealth, float maxHealth);
        void HandleOnPlayerLivesChanged(unsigned int newLifeCount);
        void HandleOnPlayerDefeated();
        void HandleOnPlayerScoreChanged(unsigned int newScore);
        void HandleOnNewPlayerSpaceshipSpawned();

        void OnNewStageStarted(GameStage* gameStage);
        void OnGameStageCountdown(unsigned int remainingSeconds);
        void OnGamePaused(bool bIsPaused);
        void OnGameFinished(bool bDefeated);

        void HideGameStageText();
    };
}
#endif
