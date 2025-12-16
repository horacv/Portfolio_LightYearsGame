#ifndef LY_GAME_APPLICATION_H
#define LY_GAME_APPLICATION_H

#include "framework/Application.h"

namespace ly
{
    /**/
	class Game final : public Application
    {
    public:
        Game();

	private:
	    void InitializeGameLevel();
    };
}
#endif