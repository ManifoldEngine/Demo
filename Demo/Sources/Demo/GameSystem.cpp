#include "GameSystem.h"

#include <Resources/Resources.h>

#include <Demo/Constants.h>
#include <Demo/PlayerSystem.h>
#include <Demo/MovementSystem.h>
#include <Demo/MovementSFXSystem.h>
#include <Demo/GravitySystem.h>
#include <Demo/CollistionSystem.h>
#include <Demo/SpriteDirectionSystem.h>
#include <Demo/LevelSystem.h>
#include <Demo/FollowingCameraSystem.h>
#include <Demo/WinConditionSystem.h>
#include <Demo/AnimStateSystem.h>
#include <Demo/EnvironmentSystem.h>

#include <Demo/UI/GameoverUISystem.h>
#include <Demo/UI/GameSuccessUISystem.h>

using GameSystemsSet = Mani::TypeList<
	GravitySystem,
	LevelSystem,
	EnvironmentSystem,
	CollisionSystem,
	PlayerSystem,
	WinConditionSystem,
	SpriteDirectionSystem,
	FollowingCameraSystem,
	MovementSystem,
	MovementSFXSystem,
	AnimStateSystem
>;

using EndOfGameUISet = Mani::TypeList<
	GameoverUISystem,
	GameSuccessUISystem
>;

void GameSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.createSystems(GameSystemsSet{});
}

void GameSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.destroySystems(GameSystemsSet{});
	world.destroySystems(EndOfGameUISet{});
}
