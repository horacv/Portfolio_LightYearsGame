#ifndef ENGINE_WORLD_H
#define ENGINE_WORLD_H

#include "Object.h"

#include "Core.h"
#include "sol/table.hpp"

#include <SFML/Graphics.hpp>

namespace ly
{
    class Application;
	class GameStage;
	class HUD;
    class Actor;

    using GameStageFactories = Map<std::string, std::function<std::shared_ptr<GameStage>(const sol::table& configData)>>;

    /**/
	class World : public Object
    {
	    friend class Application;

    public:
        explicit World(Application* owningApplication, const std::string& configFile = "", bool bEnablePause = false);

	    Application* GetApplication() const;
	    [[nodiscard]] sf::Vector2u GetWindowSize() const;

	    template<typename ActorType, typename... Args>
        Weak<ActorType> SpawnActor(Args... args);

	    // Signature<bPlayerDefeated>
	    Delegate<bool> onGameFinished;

	    // Signature<bIsPaused>
	    Delegate<bool> onSetPaused;

	    List<Shared<GameStage>> GetGameStages() const { return mGameStages; }

	protected:
	    GameStageFactories mGameStageFactories;

	    bool bEnableSetNextStage;

		virtual void BeginPlay() = 0;

	    void AddStage(const Shared<GameStage>& newStage);
	    virtual void OnSetPaused(bool bIsPaused);
	    bool SetEnablePause(const bool bEnabled) { return mEnablePause = bEnabled; }

	    template<typename HUD_Type, typename... Args>
        Weak<HUD_Type> SpawnHUD(Args... args);


    private:
        Application* mOwningApplication = nullptr;

	    bool mIsPlaying;
	    bool mEnablePause;
	    bool mIsPausedKeyPressed;
	    bool mIsPaused;

        List<Shared<Actor>> mToActivatePendingActors;
        List<Shared<Actor>> mActiveActors;
		List<Shared<GameStage>> mGameStages;

		List<Shared<GameStage>>::iterator mCurrentStageIter;
		Shared<GameStage> mPendingDestroyStage;

		Shared<HUD> mHUD;

	    void BeginPlay_Internal();
	    void Tick_Internal(float deltaTime);

	    void Render(sf::RenderWindow& renderWindow) const;
	    void RenderHUD(sf::RenderWindow& renderWindow) const;

	    bool DispatchRenderWindowEvent(const sf::Event& event);

	    void ClearPendingDestroyActors();

	    void StartStages();
	    void NextGameStage();
		virtual void InitializeGameStages() {}
		virtual void AllGameStagesFinished() {}
	};
}

namespace ly
{
    template<typename ActorType, typename... Args>
    Weak<ActorType> World::SpawnActor(Args... args)
    {
        Shared<ActorType> newPendingActor(new ActorType(this, args...));
        mToActivatePendingActors.push_back(newPendingActor);
        return newPendingActor;
    }

    template<typename HUD_Type, typename ... Args>
    Weak<HUD_Type> World::SpawnHUD(Args... args)
    {
    	Shared<HUD_Type> newHUD(new HUD_Type(this, args...));
    	mHUD = newHUD;
    	return newHUD;
    }
}

#endif