#include "framework/World.h"

#include "UI/HUD.h"
#include "framework/Actor.h"
#include "framework/Application.h"
#include "framework/Core.h"
#include "framework/TimerManager.h"
#include "gameplay/GameStage.h"

namespace ly
{
    World::World(Application* owningApplication, const std::string& configFile , const bool bEnablePause)
    : bEnableSetNextStage(true)
    , mOwningApplication(owningApplication)
    , mIsPlaying(false)
    , mEnablePause(bEnablePause)
    , mIsPausedKeyPressed(false)
    , mIsPaused(false)
    , mCurrentStageIter(mGameStages.end())
    {
        if (sol::state& luaState = owningApplication->GetLuaState(); luaState.load_file(configFile).valid())
        {
            owningApplication->GetLuaState().script_file(configFile);
        }
    }

    Application* World::GetApplication() const
    {
        return mOwningApplication;
    }

    sf::Vector2u World::GetWindowSize() const
    {
        return mOwningApplication->GetWindowSize();
    }

    void World::AddStage(const Shared<GameStage> &newStage)
    {
        mGameStages.push_back(newStage);
    }

    void World::OnSetPaused(const bool bIsPaused)
    {
        TimerManager::Get().SetAllTimersPauseState(bIsPaused);
    }

    void World::BeginPlay_Internal()
    {
        if (!mIsPlaying)
        {
            mIsPlaying = true;
            onSetPaused.BindEvent(GetWeakPtr(), &World::OnSetPaused);
            InitializeGameStages();
            StartStages();
            BeginPlay();
        }
    }

    void World::Tick_Internal(const float deltaTime)
    {
        if (!mIsPaused)
        {
            for (const Shared<Actor>& actor : mToActivatePendingActors)
            {
                mActiveActors.push_back(actor);
            }

            mToActivatePendingActors.clear();

            for (auto iter = mActiveActors.begin(); iter != mActiveActors.end();)
            {
                Actor* actor = iter->get();
                if (!actor->IsPlaying())
                {
                    actor->BeginPlay();
                }

                actor->Tick_Internal(deltaTime);
                ++iter;
            }

            if (mCurrentStageIter != mGameStages.end())
            {
                mCurrentStageIter->get()->Tick(deltaTime);
            }

            if (mPendingDestroyStage)
            {
                mPendingDestroyStage.reset();
            }
        }

        if (mHUD)
        {
            if (!mHUD->IsInitialized())
            {
                mHUD->Init(mOwningApplication->GetWindow());
            }
            mHUD->Tick(deltaTime);
        }
    }

    void World::Render(sf::RenderWindow& renderWindow) const
    {
        for (const Shared<Actor>& actor : mActiveActors)
        {
            actor->Render(renderWindow);
        }

        RenderHUD(renderWindow);
    }

    void World::RenderHUD(sf::RenderWindow& renderWindow) const
    {
        if (mHUD)
        {
            mHUD->Draw(renderWindow);
        }
    }

    bool World::DispatchRenderWindowEvent(const sf::Event& event)
    {
        if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::Escape && mEnablePause && !mIsPausedKeyPressed)
            {
                mIsPaused = !mIsPaused;
                mIsPausedKeyPressed = true;
                onSetPaused.Broadcast(mIsPaused);
                return true;
            }
        }
        if (event.type == sf::Event::KeyReleased)
        {
            if (event.key.code == sf::Keyboard::Escape)
            {
                mIsPausedKeyPressed = false;
                return true;
            }
        }

        if (!(mHUD && mHUD->IsInitialized()))
        {
            return false;
        }
        return mHUD->HandleRenderWindowEvent(event);
    }

    void World::ClearPendingDestroyActors()
    {
        for (auto iter = mActiveActors.begin(); iter != mActiveActors.end();)
        {
            if (iter->get()->IsPendingDestroy())
            {
                iter = mActiveActors.erase(iter);
            }
            else
            {
                ++iter;
            }
        }
    }

    void World::StartStages()
    {
        mCurrentStageIter = mGameStages.begin();

        if (mCurrentStageIter != mGameStages.end())
        {
            GameStage* currentStage = mCurrentStageIter->get();
            currentStage->StartStage();
            currentStage->onFinished.BindEvent(GetWeakPtr(), &World::NextGameStage);
        }
    }

    void World::NextGameStage()
    {
        if (!bEnableSetNextStage)
        {
            return;
        }

        if (mCurrentStageIter != mGameStages.end())
        {
            // This is a hack to allow this pointer to persist until the next tick.
            // This is crashing the App in macOS when broadcasting the "onFinished" delegate
            mPendingDestroyStage = *mCurrentStageIter;
        }

        mCurrentStageIter = mGameStages.erase(mCurrentStageIter);
        if (mCurrentStageIter != mGameStages.end())
        {
            GameStage* currentStage = mCurrentStageIter->get();
            currentStage->StartStage();
            currentStage->onFinished.BindEvent(GetWeakPtr(), &World::NextGameStage);
        }
        else
        {
            AllGameStagesFinished();
        }
    }
}


