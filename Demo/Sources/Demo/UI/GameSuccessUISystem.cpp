#include "GameSuccessUISystem.h"

#include <Inputs/Inputs.h>
#include <UI/UI.h>
#include <RenderAPI/Texture.h>

#include <Demo/AppContext.h>
#include <Demo/Constants.h>
#include <Demo/GameFlow.h>

constexpr std::string_view GAMESUCCESS_SPRITE = "Demo/Assets/Textures/UI/YouWin.png";
const std::string ACTION_RESTART_UI = "RestartUI";

struct GameSuccessUISystem::Storage
{
	Mani::ECS::EntityId gameSuccessId = Mani::ECS::INVALID_ID;
};

void GameSuccessUISystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	const auto materialId = AppContext::getSpriteMaterialId(registry);

	Mani::Ref<Storage> storage = registry.addSingle<Storage>();
	const auto textureId = Mani::Resources::load<Mani::Texture>(registry, GAMESUCCESS_SPRITE, DemoResourceTags::GAME);

	constexpr Mani::Vec2f size{ 1024.f, 1024.f };
	storage->gameSuccessId = Mani::UI::createSprite(registry, size, textureId, materialId, DemoResourceTags::GAME);

	registry.add<Mani::InputUser>(storage->gameSuccessId);
	Mani::Inputs::addAction(registry, storage->gameSuccessId, ACTION_RESTART_UI, Mani::EInputHints::Keyboard_R);

	Mani::Inputs::assignAllDevices(registry, storage->gameSuccessId);
}

void GameSuccessUISystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::Ref<Storage> storage = registry.getSingle<Storage>();
	registry.destroy(storage->gameSuccessId);
	registry.removeSingle<Storage>();
}

void GameSuccessUISystem::tick(Mani::ECS::Registry& registry)
{
	Mani::Ref<Storage> storage = registry.getSingle<Storage>();
	const Mani::InputAction& restart = Mani::Inputs::getAction(registry, storage->gameSuccessId, ACTION_RESTART_UI);
	if (restart.pressed())
	{
		GameFlow::restart(registry);
	}
}
