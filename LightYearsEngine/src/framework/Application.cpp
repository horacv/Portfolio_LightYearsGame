#include "framework/Application.h"

#include "framework/AssetManager.h"
#include "framework/AudioEngine.h"
#include "framework/Physics.h"
#include "framework/TimerManager.h"
#include "framework/World.h"
#include <SFML/Graphics.hpp>

namespace ly
{
	Application::Application(const std::string& configFilePath, const std::string& assetsDirectory)
	{
	    if (const sol::load_result result = mLuaState.load_file(configFilePath); !result.valid())
	        return;

	    mLuaState.open_libraries(sol::lib::base);
	    mLuaState.script_file(configFilePath);

	    mWindow.create(sf::VideoMode(mLuaState["config"]["window_width"], mLuaState["config"]["window_height"]),
	        mLuaState["config"]["title"].get<std::string>(), sf::Style::Titlebar | sf::Style::Close);

	    mCleanCycleInterval = mLuaState["config"]["clean_cycle_sec"].get_or(3.0f);
	    mTargetFrameRate = mLuaState["config"]["target_fps"].get_or(60.0f);

	    AssetManager::Get().SetAssetRootDirectory(assetsDirectory);

	    AudioEngine::SetWindowSize(mLuaState["config"]["window_width"], mLuaState["config"]["window_height"]);
	    AudioEngine::SetSoundBankRootDirectory(assetsDirectory + mLuaState["config"]["soundbanks_dir"].get_or<std::string>(""));
	    AudioEngine::SetMasterSoundBankFiles(mLuaState["assets"]["soundbank_files"]["master"], mLuaState["assets"]["soundbank_files"]["master_strings"]);
	    AudioEngine::Initialize();
	}

	sf::Vector2u Application::GetWindowSize() const
	{
		return mWindow.getSize();
	}

	void Application::Run()
	{
		mTickClock.restart();
		float accumulatedTime = 0.f;
		const float targetDeltaTime = 1.f / mTargetFrameRate;

		while (mWindow.isOpen())
		{
            auto windowEvent = sf::Event();
			while (mWindow.pollEvent(windowEvent))
			{
				if (windowEvent.type == sf::Event::Closed)
				{
					QuitApplication();
				}
				else
				{
					(void)DispatchRenderWindowEvent(windowEvent);
				}
			}

			const float frameDeltaTime = mTickClock.restart().asSeconds();
			accumulatedTime += frameDeltaTime;

		    // Core Game Loop
			while (accumulatedTime >= targetDeltaTime)
			{
				accumulatedTime -= targetDeltaTime;
				Tick_Internal(targetDeltaTime);
				Render_Internal();
			}
		}
	}

	void Application::QuitApplication()
	{
	    AudioEngine::Terminate();
		mWindow.close();
	}

	void Application::Tick_Internal(const float deltaTime)
	{
        TickWorld(deltaTime);
		TimerManager::Get().Tick(deltaTime);
        Physics::Get().Tick(deltaTime);
		AudioEngine::Update();
		CleanWorldAndAssets();
		HandlePendingWorld();
	}

	void Application::TickWorld(const float deltaTime) const
	{
		if (mCurrentWorld)
		{
			mCurrentWorld->BeginPlay_Internal();
			mCurrentWorld->Tick_Internal(deltaTime);
		}
	}

	void Application::CleanWorldAndAssets()
	{
		if (mCleanCycleClock.getElapsedTime().asSeconds() >= mCleanCycleInterval)
		{
			mCleanCycleClock.restart();
			AssetManager::Get().ClearUnusedAssets();

			if (mCurrentWorld)
			{
				mCurrentWorld->ClearPendingDestroyActors();
			}
		}
	}

	void Application::HandlePendingWorld()
	{
		if (mPendingWorld && mPendingWorld != mCurrentWorld)
		{
			mCurrentWorld = std::move(mPendingWorld);
			Physics::Cleanup();
			mPendingWorld.reset();
		}
	}

	void Application::Render_Internal()
	{
		mWindow.clear();

		if (mCurrentWorld)
		{
			mCurrentWorld->Render(mWindow);
		}

		mWindow.display();
	}

	bool Application::DispatchRenderWindowEvent(const sf::Event& event) const
	{
		if (!mCurrentWorld)
		{
			return false;
		}
		return mCurrentWorld->DispatchRenderWindowEvent(event);
	}
}
