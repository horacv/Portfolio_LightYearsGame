#include "gameplay/BossStage.h"

#include "enemy/Boss.h"
#include "framework/World.h"

namespace ly
{
    BossStage::BossStage(World* world, const sol::table& configData)
    : GameStage(world, configData)
    {}

    void BossStage::StartStage()
    {
        TimerManager::Get().SetTimer(GetWeakPtr(), &BossStage::SpawnBoss, mSpawnBossTimer,GetInitialSpawnDelay(),false);
        GameStage::StartStage();
    }

    void BossStage::OnBossDestroyed(Object* boss)
    {
        EndStage();
    }

    void BossStage::SpawnBoss()
    {
        const World* world = GetWorld();
        sol::state& luaState = world->GetApplication()->GetLuaState();
        const Weak<Boss> newBoss = GetWorld()->SpawnActor<Boss>(luaState["current_level"]["enemies"]["boss"]);
        const sf::Vector2u windowSize = GetWorld()->GetWindowSize();
        newBoss.lock()->SetActorLocation(sf::Vector2f(static_cast<float>(windowSize.x) * 0.5f, 200.f));
        newBoss.lock()->onDestroy.BindEvent(GetWeakPtr(), &BossStage::OnBossDestroyed);
    }
}
