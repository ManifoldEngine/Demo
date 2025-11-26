#include "GameSuccessUISystem.h"

#include <Inputs/Inputs.h>
#include <UI/UI.h>

#include <Demo/Constants.h>
#include <Demo/GameFlow.h>

constexpr std::string_view GAMESUCCESS_SPRITE = "Demo/Assets/Textures/UI/YouWin.sprite";
const std::string ACTION_RESTART_UI = "RestartUI";

struct GameSuccessUISystem::Storage
{
	Mani::ECS::EntityId gameSuccessId = Mani::ECS::INVALID_ID;
};

void GameSuccessUISystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Storage& storage = *registry.addSingle<Storage>();
	storage.gameSuccessId = Mani::UI::createSprite(registry, GAMESUCCESS_SPRITE, DemoResourceTags::GAME);

	registry.add<Mani::InputUser>(storage.gameSuccessId);
	Mani::InputsStatics::addAction(registry, storage.gameSuccessId, ACTION_RESTART_UI, Mani::EInputHints::Keyboard_R);

	Mani::InputsStatics::assignAllDevices(registry, storage.gameSuccessId);
}

void GameSuccessUISystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Storage& storage = *registry.getSingle<Storage>();
	registry.destroy(storage.gameSuccessId);
	registry.removeSingle<Storage>();
}

void GameSuccessUISystem::tick(Mani::ECS::Registry& registry)
{
	Storage& storage = *registry.getSingle<Storage>();
	const Mani::InputAction& restart = Mani::InputsStatics::getAction(registry, storage.gameSuccessId, ACTION_RESTART_UI);
	if (restart.pressed())
	{
		GameFlow::restart(registry);
	}
}
