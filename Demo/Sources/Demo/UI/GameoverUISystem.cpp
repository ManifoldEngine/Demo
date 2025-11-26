#include "GameoverUISystem.h"

#include <Inputs/Inputs.h>
#include <UI/UI.h>

#include <Demo/Constants.h>
#include <Demo/GameFlow.h>

constexpr std::string_view GAMEOVER_SPRITE = "Demo/Assets/Textures/UI/Gameover.sprite";
const std::string ACTION_RESTART_UI = "RestartUI";

struct GameoverUISystem::Storage
{
	Mani::ECS::EntityId gameoverId = Mani::ECS::INVALID_ID;
};

void GameoverUISystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Storage& storage = *registry.addSingle<Storage>();
	storage.gameoverId = Mani::UI::createSprite(registry, GAMEOVER_SPRITE, DemoResourceTags::GAME);

	registry.add<Mani::InputUser>(storage.gameoverId);
	Mani::InputsStatics::addAction(registry, storage.gameoverId, ACTION_RESTART_UI, Mani::EInputHints::Keyboard_R);

	Mani::InputsStatics::assignAllDevices(registry, storage.gameoverId);
}

void GameoverUISystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Storage& storage = *registry.getSingle<Storage>();
	registry.destroy(storage.gameoverId);
	registry.removeSingle<Storage>();
}

void GameoverUISystem::tick(Mani::ECS::Registry& registry)
{
	Storage& storage = *registry.getSingle<Storage>();
	const Mani::InputAction& restart = Mani::InputsStatics::getAction(registry, storage.gameoverId, ACTION_RESTART_UI);
	if (restart.pressed())
	{
		GameFlow::restart(registry);
	}
}
