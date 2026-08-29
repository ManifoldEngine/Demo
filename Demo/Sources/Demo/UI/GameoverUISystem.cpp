#include "GameoverUISystem.h"

#include <Resources/Resources.h>
#include <Inputs/Inputs.h>
#include <UI/UI.h>
#include <RenderAPI/Texture.h>

#include <Demo/Constants.h>
#include <Demo/GameFlow.h>
#include <Demo/AppContext.h>

constexpr std::string_view GAMEOVER_SPRITE = "Demo/Assets/Textures/UI/Gameover.png";
const std::string ACTION_RESTART_UI = "RestartUI";

struct GameoverUISystem::Storage
{
	Mani::ECS::EntityId gameoverId = Mani::ECS::INVALID_ID;
};

void GameoverUISystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	const auto materialId = AppContext::getSpriteMaterialId(registry);

	Mani::Ref<Storage> storage = registry.addSingle<Storage>();
	const auto textureId = Mani::Resources::load<Mani::Texture>(registry, GAMEOVER_SPRITE);
	
	constexpr Mani::Vec2f size{ 1024.f, 1024.f };
	storage->gameoverId = Mani::UI::createSprite(registry, size, textureId, materialId, DemoResourceTags::GAME);

	registry.add<Mani::InputUser>(storage->gameoverId);
	Mani::Inputs::addAction(registry, storage->gameoverId, ACTION_RESTART_UI, Mani::EInputHints::Keyboard_R);

	Mani::Inputs::assignAllDevices(registry, storage->gameoverId);
}

void GameoverUISystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::Ref<Storage> storage = registry.getSingle<Storage>();
	registry.destroy(storage->gameoverId);
	registry.removeSingle<Storage>();
}

void GameoverUISystem::tick(Mani::ECS::Registry& registry)
{
	Mani::Ref<Storage> storage = registry.getSingle<Storage>();
	const Mani::InputAction& restart = Mani::Inputs::getAction(registry, storage->gameoverId, ACTION_RESTART_UI);
	if (restart.pressed())
	{
		GameFlow::restart(registry);
	}
}
