#ifndef LY_ENEMY_VANGUARD_H
#define LY_ENEMY_VANGUARD_H

#include "enemy/EnemySpaceship.h"

#include "weapon/ProjectileShooter.h"

namespace ly
{
	class Vanguard final : public EnemySpaceship
	{
	public:
		explicit Vanguard(World* owningWorld, const sol::table& config = sol::lua_nil);

		void Tick(float deltaTime) override;

	private:
		Unique<ProjectileShooter> mShooter;

		void Shoot() override;

	};
}
#endif
