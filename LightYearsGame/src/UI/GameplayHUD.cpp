#include "UI/GameplayHUD.h"

#include "framework/AudioEngine.h"
#include "framework/MathUtility.h"
#include "framework/World.h"
#include "gameplay/GameStage.h"
#include "player/Player.h"
#include "player/PlayerManager.h"
#include "player/PlayerSpaceship.h"

namespace ly
{
    GameplayHUD::GameplayHUD(World* world, const sol::table& config)
    : HUD(world)
    , mPlayerLifeIcon(this, config["player_life_icon_widget"].get_or<sol::table>(sol::lua_nil))
    , mPlayerScoreIcon(this, config["player_score_icon_widget"].get_or<sol::table>(sol::lua_nil))
    , mFramerateWidget(this, config["framerate_text_widget"].get_or<sol::table>(sol::lua_nil))
    , mPlayerHealthGauge(this, config["player_health_gauge_widget"].get_or<sol::table>(sol::lua_nil))
    , mPlayerLifeCountText(this, config["player_life_text_widget"].get_or<sol::table>(sol::lua_nil))
    , mPlayerScoreText(this, config["player_score_text_widget"].get_or<sol::table>(sol::lua_nil))
    , mWinLoseText(this, config["player_win_lose_text_widget"].get_or<sol::table>(sol::lua_nil))
    , mFinalScoreText(this, config["player_final_score_text_widget"].get_or<sol::table>(sol::lua_nil))
    , mRestartButton(this, config["restart_button"].get_or<sol::table>(sol::lua_nil))
    , mQuitButton(this, config["quit_button"].get_or<sol::table>(sol::lua_nil))
    , mGameStageText(this, config["game_stage_text_widget"].get_or<sol::table>(sol::lua_nil))
    , mPlayerHealthyColor(sf::Color(config["player_color_healthy"]["r"].get_or(0), config["player_color_healthy"]["g"].get_or(0),
        config["player_color_healthy"]["b"].get_or(0), config["player_color_healthy"]["a"].get_or(0)))
    , mPlayerHealthCriticalColor(sf::Color(config["player_color_critical"]["r"].get_or(0), config["player_color_critical"]["g"].get_or(0),
        config["player_color_critical"]["b"].get_or(0), config["player_color_critical"]["a"].get_or(0)))
    , mDamagedColorThreshold(config["player_critical_health_value_normalized"].get_or<float>(0.3))
    {
        mWinLoseText.SetVisibility(false);
        mFinalScoreText.SetVisibility(false);
        mRestartButton.SetVisibility(false);
        mQuitButton.SetVisibility(false);
        mGameStageText.SetVisibility(false);
    }

    void GameplayHUD::Init(const sf::RenderWindow& window)
    {
        HUD::Init(window);

        const sf::Vector2u windowSize = window.getSize();
        mPlayerHealthGauge.SetWidgetPosition(sf::Vector2f(10.f, static_cast<float>(windowSize.y) - 50.f));

        const sf::FloatRect gaugeBound = mPlayerHealthGauge.GetBounds();
        const sf::Vector2f gaugePosition = mPlayerHealthGauge.GetWidgetPosition();
        mPlayerLifeIcon.SetWidgetPosition(sf::Vector2f(gaugePosition.x + gaugeBound.width + mWidgetPadding,gaugePosition.y + gaugeBound.height));

        const sf::FloatRect lifeIconBound = mPlayerLifeIcon.GetBounds();
        const sf::Vector2f lifeIconPosition = mPlayerLifeIcon.GetWidgetPosition();
        mPlayerLifeCountText.SetWidgetPosition(sf::Vector2f(lifeIconPosition.x + lifeIconBound.width + mWidgetPadding,lifeIconPosition.y - lifeIconBound.height));

        const sf::FloatRect PlayerLifeCountTextBound = mPlayerLifeCountText.GetBounds();
        const sf::Vector2f PlayerLifeCountTextPosition = mPlayerLifeCountText.GetWidgetPosition();
        mPlayerScoreIcon.SetWidgetPosition(sf::Vector2f(static_cast<float>(PlayerLifeCountTextPosition.x + PlayerLifeCountTextBound.width + mWidgetPadding * 2.5), gaugePosition.y));

        const sf::FloatRect PlayerScoreIconBound = mPlayerScoreIcon.GetBounds();
        const sf::Vector2f PlayerScoreIconPosition = mPlayerScoreIcon.GetWidgetPosition();
        mPlayerScoreText.SetWidgetPosition(sf::Vector2f(PlayerScoreIconPosition.x + PlayerScoreIconBound.width + mWidgetPadding, lifeIconPosition.y - lifeIconBound.height));

        const sf::FloatRect WinLoseTextBound = mWinLoseText.GetBounds();
        mWinLoseText.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - WinLoseTextBound.width * 0.5f, 100.f));

        const sf::FloatRect FinalScoreTextBound = mFinalScoreText.GetBounds();
        mFinalScoreText.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - FinalScoreTextBound.width * 0.5f,mWinLoseText.GetWidgetPosition().y + WinLoseTextBound.height + mWidgetPadding));

        const sf::FloatRect RestartButtonBound = mRestartButton.GetBounds();
        mRestartButton.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - RestartButtonBound.width * 0.5f, static_cast<float>(windowSize.y) * 0.5f));

        const sf::FloatRect QuitButtonBound = mQuitButton.GetBounds();
        mQuitButton.SetWidgetPosition(mRestartButton.GetWidgetPosition() + sf::Vector2f(0.f, QuitButtonBound.height + mWidgetPadding));

        mRestartButton.onButtonPressed.BindEvent(GetWeakPtr(), &GameplayHUD::OnRestartButtonClicked);
        mQuitButton.onButtonPressed.BindEvent(GetWeakPtr(), &GameplayHUD::OnQuitButtonClicked);
        mRestartButton.onButtonHovered.BindEvent(GetWeakPtr(), &GameplayHUD::HandleOnButtonHovered);
        mQuitButton.onButtonHovered.BindEvent(GetWeakPtr(), &GameplayHUD::HandleOnButtonHovered);

        const sf::FloatRect GameStageCountdownTextBound = mGameStageText.GetBounds();
        mGameStageText.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - GameStageCountdownTextBound.width * 0.5f,
            static_cast<float>(windowSize.y) * 0.5f - GameStageCountdownTextBound.height * 2.f));

        Player* player;
        if (PlayerManager::Get().GetPlayer(player, 0))
        {
            player->onLifeChanged.BindEvent(GetWeakPtr(), &GameplayHUD::HandleOnPlayerLivesChanged);
            player->onNewPlayerSpaceshipSpawned.BindEvent(GetWeakPtr(), &GameplayHUD::HandleOnNewPlayerSpaceshipSpawned);
            player->onLifeExhausted.BindEvent(GetWeakPtr(), &GameplayHUD::HandleOnPlayerDefeated);
            player->onScoreChanged.BindEvent(GetWeakPtr(), &GameplayHUD::HandleOnPlayerScoreChanged);
            RefreshPlayerHealthWidgets();
        }

        World* world = GetOwningWorld();
        world->onSetPaused.BindEvent(GetWeakPtr(), &GameplayHUD::OnGamePaused);
        world->onGameFinished.BindEvent(GetWeakPtr(), &GameplayHUD::OnGameFinished);

        const List<Shared<GameStage>> GameStages = world->GetGameStages();
        for (auto iter = GameStages.begin(); iter != GameStages.end(); ++iter)
        {
            iter->get()->onStart.BindEvent(GetWeakPtr(), &GameplayHUD::OnNewStageStarted);
            iter->get()->onCountdown.BindEvent(GetWeakPtr(), &GameplayHUD::OnGameStageCountdown);
        }
    }

    void GameplayHUD::Draw(sf::RenderWindow& window)
    {
        mFramerateWidget.Draw(window);
        mPlayerHealthGauge.Draw(window);
        mPlayerLifeIcon.Draw(window);
        mPlayerLifeCountText.Draw(window);
        mPlayerScoreIcon.Draw(window);
        mPlayerScoreText.Draw(window);

        mWinLoseText.Draw(window);
        mFinalScoreText.Draw(window);
        mRestartButton.Draw(window);
        mQuitButton.Draw(window);

        mGameStageText.Draw(window);
    }

    void GameplayHUD::Tick(const float deltaTime)
    {
        const int fps = static_cast<int>(1 / deltaTime);
        mFramerateWidget.SetText(std::string("FPS: " + std::to_string(fps)));
    }

    void GameplayHUD::RefreshPlayerHealthWidgets()
    {
        Player* player;
        if (!PlayerManager::Get().GetPlayer(player, 0))
        {
            return;
        }

        const auto& playerSpaceship = player->GetCurrentPlayerSpaceship();
        if (!playerSpaceship.expired())
        {
            HealthComponent& healthComponent = playerSpaceship.lock()->GetHealthComponent();
            mPlayerHealthGauge.SetValue(healthComponent.GetHealth(), healthComponent.GetMaxHealth());
            mPlayerLifeCountText.SetText(std::to_string(player->GetLifeCount()));

            if (!playerSpaceship.lock()->IsPendingDestroy())
            {
                healthComponent.onHealthChanged.BindEvent(GetWeakPtr(), &GameplayHUD::HandleOnPlayerHealthChanged);
            }
        }
    }

    bool GameplayHUD::HandleRenderWindowEvent(const sf::Event& event)
    {
        if (mRestartButton.HandleRenderWindowEvent(event))
        {
            return true;
        }
        if (mQuitButton.HandleRenderWindowEvent(event))
        {
            return true;
        }
        return HUD::HandleRenderWindowEvent(event);
    }

    void GameplayHUD::OnRestartButtonClicked()
    {
        mRestartButton.SetVisibility(false);
        mQuitButton.SetVisibility(false);

        sol::state& luaState = GetOwningWorld()->GetApplication()->GetLuaState();
        (void)AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["sfx_ambience"]);
        const bool bMusicStopped = AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"]);
        const AudioInstance* instance = AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["ui_restart_game"]);

        if (bMusicStopped && instance->isValid())
        {
            AudioDescription* description;
            instance->getDescription(&description);

            int eventLengthMs;
            description->getLength(&eventLengthMs);

            TimerManager::Get().SetTimer(GetWeakPtr(), &GameplayHUD::BroadcastRestartGame,
                mRestartGameTimerHandle, MillisecondsToSeconds(eventLengthMs));
        }
        else
        {
            BroadcastRestartGame();
        }
    }

    void GameplayHUD::OnQuitButtonClicked()
    {
        mRestartButton.SetVisibility(false);
        mQuitButton.SetVisibility(false);

        sol::state& luaState = GetOwningWorld()->GetApplication()->GetLuaState();
        (void)AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["sfx_ambience"]);
        const bool bMusicStopped = AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"]);
        const AudioInstance* instance = AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["ui_quit_game"]);

        if (bMusicStopped && instance->isValid())
        {
            AudioDescription* description;
            instance->getDescription(&description);

            int eventLengthMs;
            description->getLength(&eventLengthMs);

            TimerManager::Get().SetTimer(GetWeakPtr(), &GameplayHUD::BroadcastQuitGame,
                mQuitGameTimerHandle, MillisecondsToSeconds(eventLengthMs));
        }
        else
        {
            BroadcastQuitGame();
        }
    }

    void GameplayHUD::HandleOnButtonHovered(const bool bHovered)
    {
        if (bHovered)
        {
            sol::state& luaState = GetOwningWorld()->GetApplication()->GetLuaState();
            (void)AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["ui_button_on_hovered"]);
        }
    }

    void GameplayHUD::BroadcastRestartGame()
    {
        onRestartButtonSequenceEnded.Broadcast();
    }
    void GameplayHUD::BroadcastQuitGame()
    {
        onQuitButtonSequenceEnded.Broadcast();
    }

    void GameplayHUD::HandleOnPlayerHealthChanged(const float delta, const float newHealth, const float maxHealth)
    {
        mPlayerHealthGauge.SetValue(newHealth, maxHealth);

        const sf::Color fillColor = newHealth / maxHealth > mDamagedColorThreshold ? mPlayerHealthyColor : mPlayerHealthCriticalColor;
        mPlayerHealthGauge.SetFillColor(fillColor);
    }

    void GameplayHUD::HandleOnPlayerLivesChanged(unsigned int newLifeCount)
    {
        RefreshPlayerHealthWidgets();
    }

    void GameplayHUD::HandleOnPlayerDefeated()
    {
        RefreshPlayerHealthWidgets();
    }

    void GameplayHUD::HandleOnPlayerScoreChanged(const unsigned int newScore)
    {
        const sol::state& luaState = GetLuaState();

        mPlayerScoreText.SetText(std::to_string(newScore));
        mFinalScoreText.SetText(luaState["current_level"]["hud"]["player_final_score_text_widget"]["text"].get_or<std::string>("") + std::to_string(newScore));
    }

    void GameplayHUD::HandleOnNewPlayerSpaceshipSpawned()
    {
        RefreshPlayerHealthWidgets();
    }

    void GameplayHUD::OnNewStageStarted(GameStage* gameStage)
    {
        const std::string& stageName = gameStage->GetStageName();
        if (!stageName.empty())
        {
            const sf::Vector2u windowSize = GetOwningWorld()->GetWindowSize();

            mGameStageText.SetCharacterSize(42);
            mGameStageText.SetVisibility(true);
            mGameStageText.SetText(stageName);
            const sf::FloatRect GameStageCountdownTextBound = mGameStageText.GetBounds();
            mGameStageText.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - GameStageCountdownTextBound.width * 0.5f,
                static_cast<float>(windowSize.y) * 0.5f - GameStageCountdownTextBound.height * 1.5f));

            TimerManager::Get().SetTimer(GetWeakPtr(), &GameplayHUD::HideGameStageText, mGameStageTextTimerHandle, 2.5f);
        }
        gameStage->onCountdown.BindEvent(GetWeakPtr(), &GameplayHUD::OnGameStageCountdown);
    }

    void GameplayHUD::OnGameStageCountdown(const unsigned int remainingSeconds)
    {
        const sf::Vector2u windowSize = GetOwningWorld()->GetWindowSize();

        mGameStageText.SetCharacterSize(128);
        mGameStageText.SetVisibility(true);
        mGameStageText.SetText(std::to_string(remainingSeconds));

        const sf::FloatRect GameStageCountdownTextBound = mGameStageText.GetBounds();
        mGameStageText.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - GameStageCountdownTextBound.width * 0.5f,
            static_cast<float>(windowSize.y) * 0.5f - GameStageCountdownTextBound.height * 1.5f));
    }

    void GameplayHUD::OnGameFinished(const bool bDefeated)
    {
        const sol::state& luaState = GetLuaState();
        const std::string text = bDefeated
        ? luaState["current_level"]["hud"]["player_win_lose_text_widget"]["text_lose"].get_or<std::string>("")
        : luaState["current_level"]["hud"]["on_game_over_success_text"]["text_win"].get_or<std::string>("");

        mWinLoseText.SetText(text);

        const sf::Vector2u windowSize = GetOwningWorld()->GetWindowSize();
        mWinLoseText.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - mWinLoseText.GetBounds().width * 0.5f, mWinLoseText.GetWidgetPosition().y));
        mFinalScoreText.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - mFinalScoreText.GetBounds().width * 0.5f, mFinalScoreText.GetWidgetPosition().y));

        mWinLoseText.SetVisibility(true);
        mFinalScoreText.SetVisibility(true);
        mRestartButton.SetVisibility(true);
        mQuitButton.SetVisibility(true);
    }

    void GameplayHUD::OnGamePaused(const bool bIsPaused)
    {
        if (bIsPaused)
        {
            const sf::Vector2u windowSize = GetOwningWorld()->GetWindowSize();
            const sol::state& luaState = GetLuaState();

            mGameStageText.SetCharacterSize(luaState["current_level"]["hud"]["on_game_paused_text_widget"]["character_size"].get_or(0));
            mGameStageText.SetVisibility(true);
            mGameStageText.SetText(luaState["current_level"]["hud"]["on_game_paused_text_widget"]["text"].get_or<std::string>(""));

            const sf::FloatRect GameStageCountdownTextBound = mGameStageText.GetBounds();
            mGameStageText.SetWidgetPosition(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - GameStageCountdownTextBound.width * 0.5f,
                static_cast<float>(windowSize.y) * 0.5f - GameStageCountdownTextBound.height * 1.5f));
        }
        else
        {
            mGameStageText.SetVisibility(false);
        }
    }

    void GameplayHUD::HideGameStageText()
    {
        mGameStageText.SetVisibility(false);
    }
}
