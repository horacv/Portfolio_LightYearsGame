#include "UI/MainMenuHUD.h"

#include "framework/AudioEngine.h"
#include "framework/MathUtility.h"
#include "framework/TimerManager.h"

namespace ly
{
    MainMenuHUD::MainMenuHUD(World* world, const sol::table& config)
    : HUD(world)
    , mTitleText(this, config["title_widget"].get_or<sol::table>(sol::lua_nil))
    , mStartButton(this, config["start_button"].get_or<sol::table>(sol::lua_nil))
    , mQuitButton(this, config["quit_button"].get_or<sol::table>(sol::lua_nil))
    {}

    void MainMenuHUD::Init(const sf::RenderWindow& window)
    {
        HUD::Init(window);

        const sf::Vector2u windowSize = window.getSize();

        // TITLE
        const sf::FloatRect titleTextBound = mTitleText.GetBounds();
        const auto titleTextPosition = sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - titleTextBound.width * 0.5f, 180.f);
        mTitleText.SetWidgetPosition(sf::Vector2f(titleTextPosition));

        // START BUTTON
        const sf::FloatRect startButtonBound = mStartButton.GetBounds();
        const auto startButtonPosition = sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f - startButtonBound.width * 0.5f,
            static_cast<float>(windowSize.y) * 0.5f);
        mStartButton.SetWidgetPosition(startButtonPosition);

        // QUIT BUTTON
        mQuitButton.SetWidgetPosition(mStartButton.GetWidgetPosition() + sf::Vector2f(0.f, 75.f) );

        mStartButton.onButtonPressed.BindEvent(GetWeakPtr(), &MainMenuHUD::HandleStartButtonClicked);
        mQuitButton.onButtonPressed.BindEvent(GetWeakPtr(), &MainMenuHUD::HandleQuitButtonClicked);
        mStartButton.onButtonHovered.BindEvent(GetWeakPtr(), &MainMenuHUD::HandleOnButtonHovered);
        mQuitButton.onButtonHovered.BindEvent(GetWeakPtr(), &MainMenuHUD::HandleOnButtonHovered);
    }

    void MainMenuHUD::Draw(sf::RenderWindow &window)
    {
        mTitleText.Draw(window);
        mStartButton.Draw(window);
        mQuitButton.Draw(window);
    }

    bool MainMenuHUD::HandleRenderWindowEvent(const sf::Event& event)
    {
        return mStartButton.HandleRenderWindowEvent(event) ||
               mQuitButton.HandleRenderWindowEvent(event) ||
               HUD::HandleRenderWindowEvent(event);
    }

    void MainMenuHUD::HandleStartButtonClicked()
    {
        mStartButton.SetVisibility(false);
        mQuitButton.SetVisibility(false);

        sol::state& luaState = GetOwningWorld()->GetApplication()->GetLuaState();
        const bool bMusicStopped = AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"]);
        const AudioInstance* instance = AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["ui_start_game"]);

        if (bMusicStopped && instance->isValid())
        {
            AudioDescription* description;
            instance->getDescription(&description);

            int eventLengthMs;
            description->getLength(&eventLengthMs);

            TimerManager::Get().SetTimer(GetWeakPtr(), &MainMenuHUD::BroadcastStartGame,
                mStartGameTimerHandle, MillisecondsToSeconds(eventLengthMs));
        }
        else
        {
            BroadcastStartGame();
        }
    }

    void MainMenuHUD::HandleQuitButtonClicked()
    {
        mStartButton.SetVisibility(false);
        mQuitButton.SetVisibility(false);

        sol::state& luaState = GetOwningWorld()->GetApplication()->GetLuaState();
        const bool bMusicStopped = AudioEngine::StopAllEventsInBus(luaState["assets"]["audio_buses"]["music_master"]);
        const AudioInstance* instance = AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["ui_quit_game"]);

        if (bMusicStopped && instance->isValid())
        {
            AudioDescription* description;
            instance->getDescription(&description);

            int eventLengthMs;
            description->getLength(&eventLengthMs);

            TimerManager::Get().SetTimer(GetWeakPtr(), &MainMenuHUD::BroadcastQuitGame,
                mQuitGameTimerHandle, MillisecondsToSeconds(eventLengthMs));
        }
        else
        {
            BroadcastQuitGame();
        }
    }

    void MainMenuHUD::HandleOnButtonHovered(const bool bHovered) const
    {
        if (bHovered)
        {
            sol::state& luaState = GetOwningWorld()->GetApplication()->GetLuaState();
            (void)AudioEngine::PlayEvent(luaState["assets"]["audio_events"]["ui_button_on_hovered"]);
        }
    }

    void MainMenuHUD::BroadcastStartGame()
    {
        onStartButtonSequenceEnded.Broadcast();
    }

    void MainMenuHUD::BroadcastQuitGame()
    {
        onQuitButtonSequenceEnded.Broadcast();
    }
}
