#include "enemy/Vanguard.h"

#include "weapon/ProjectileShooter.h"

namespace ly
{
	Vanguard::Vanguard(World* owningWorld, const sol::table& config)
	: EnemySpaceship(owningWorld, config)
	, mShooter(new ProjectileShooter(this,config["weapons"]["shooter"].get_or<sol::table>(sol::lua_nil)))
	{}

	void Vanguard::Tick(const float deltaTime)
	{
		EnemySpaceship::Tick(deltaTime);

		Shoot();
	}

	void Vanguard::Shoot()
	{
		EnemySpaceship::Shoot();

		if (mShooter)
		{
			mShooter->Shoot();
		}
	}
}
