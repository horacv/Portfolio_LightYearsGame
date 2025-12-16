#ifndef ENGINE_APPLICATION_H
#define ENGINE_APPLICATION_H

#include "Core.h"

#include "sol/state.hpp"
#include <SFML/Graphics.hpp>

namespace ly
{
    class World;

	class Application
	{
	public:

		explicit Application(const std::string& configFilePath, const std::string& assetsDirectory);
		virtual ~Application() = default;

		const sf::RenderWindow& GetWindow() const { return mWindow; }
		sf::Vector2u GetWindowSize() const;
	    sol::state& GetLuaState() { return mLuaState; }

		void Run();

	    template<typename WorldType, typename... Args>
        Weak<WorldType> LoadWorld(Args... args);

		void QuitApplication();

    private:
		sf::RenderWindow mWindow;
	    sol::state mLuaState;

        Shared<World> mCurrentWorld = nullptr;
		Shared<World> mPendingWorld = nullptr;

		sf::Clock mTickClock;
        sf::Clock mCleanCycleClock;
        float mCleanCycleInterval;
        float mTargetFrameRate;

		void Tick_Internal(float deltaTime);
		void TickWorld(float deltaTime) const;
		void CleanWorldAndAssets();
		void HandlePendingWorld();

		void Render_Internal();

		bool DispatchRenderWindowEvent(const sf::Event& event) const;
	};
}

namespace ly
{
    template<typename WorldType, typename... Args>
    Weak<WorldType> Application::LoadWorld(Args... args)
    {
        Shared<WorldType> newWorld(new WorldType(this, args...));
        mPendingWorld = newWorld;
        return newWorld;
    }
}
#endif