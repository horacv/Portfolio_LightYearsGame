#ifndef LY_GAME_LEVEL_ONE_H
#define LY_GAME_LEVEL_ONE_H

#include "framework/World.h"

#include "framework/TimerManager.h"

namespace ly
{
    class GameplayHUD;
    class PlayerSpaceship;

    /**/
	class GameLevelOne final : public World
	{
	public:
		explicit GameLevelOne(Application* application, const std::string& configFile = "");

	protected:
	   void BeginPlay() override;

	private:
		TimerHandle mTimerHandle;

		Weak<PlayerSpaceship> mPlayerSpaceship;
		Weak<GameplayHUD> mGameplayHUD;

	    TimerHandle mOnFinishGameSequenceEndTimerHandle;

	    bool bGameOverDefeated;

	    void InitializeGameStages() override;

	    void SpawnCosmetics();
	    void CreateNewPlayer();

		void HandleOnPlayerSpaceshipDestroyed(Object* playerSpaceship);

	    void RestartGame() const;
		void SetGameOver();
		void QuitGame() const;
	    void AllGameStagesFinished() override;

	    void OnSetPaused(bool bIsPaused) override;

	    void BroadcastOnGameFinishedVictory();
	    void BroadcastOnGameFinishedDefeated();
	};
}

#endif