#include "PlayerSystem.h"

#include <Resources/Resources.h>

#include <Animation/Animation.h>

#include <RenderAPI/Components/MeshRendering.h>
#include <RenderAPI/Shader.h>
#include <RenderAPI/Colors.h>
#include <RenderAPI/Texture.h>
#include <RenderAPI/Sprite.h>

#include <Inputs/Inputs.h>
#include <Inputs/InputSystem.h>
#include <OpenGL/Inputs/OpenGLInputSystem.h>

#include <Demo/AppContext.h>
#include <Demo/Constants.h>
#include <Demo/Movement.h>
#include <Demo/MovementSFX.h>
#include <Demo/Terrain.h>
#include <Demo/Player.h>
#include <Demo/LevelSystem.h>
#include <Demo/GameFlow.h>
#include <Demo/AnimConfig.h>

const std::string ACTION_MOVE = "move";
const std::string ACTION_JUMP = "jump";
const std::string ACTION_RESTART = "restart";

constexpr std::string_view CHARACTER_TEXTURE = "Demo/Assets/Textures/Characters/character046.png";

constexpr std::string_view CHARACTER_IDLE_ANIM = "Demo/Assets/Animations/player_idle.json";
constexpr std::string_view CHARACTER_RUN_ANIM = "Demo/Assets/Animations/player_run.json";
constexpr std::string_view CHARACTER_JUMP_ANIM = "Demo/Assets/Animations/player_jump.json";

constexpr float MOVE_FORCE = 20.f;
constexpr float AIR_MOVE_FORCE = 7.f;
constexpr float JUMP_FORCE = 600.f;

constexpr Mani::Vec3f SPAWN_POSITION = Mani::Vec3f{ 10.f, 10.f, 0.f };

void PlayerSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	const auto materialId = AppContext::getSpriteMaterialId(registry);

	world.initializeDependency<Mani::InputSystem>();
	world.initializeDependency<Mani::OpenGLInputSystem>();

	Mani::ECS::EntityId playerId = registry.create();
	auto [position, rotation, scale] = registry.addMany<Mani::Position, Mani::Rotation, Mani::Scale>(playerId);
	*position = SPAWN_POSITION;

	registry.add<Player>(playerId);
	registry.add<Movement>(playerId);
	registry.add<MovementSFX>(playerId);

	{
		// visuals
		const auto textureId = Mani::Resources::load<Mani::Texture>(registry, CHARACTER_TEXTURE, DemoResourceTags::GAME);

		constexpr Mani::Vec2f size{ 2.f, 2.f };
		Mani::Sprites::addRendering(registry, playerId, size, textureId, materialId, DemoResourceTags::GAME);
		
		Mani::Ref<Mani::Animator> animator = registry.add<Mani::Animator>(playerId);
		animator->playRate = 1.f / 24.f;

		registry.add<AnimState>(playerId);
		Mani::Ref<AnimConfig> animConfig = registry.add<AnimConfig>(playerId);
		animConfig->idleResourceId = Mani::Resources::load<Mani::Animation>(registry, CHARACTER_IDLE_ANIM, DemoResourceTags::GAME);
		animConfig->runResourceId = Mani::Resources::load<Mani::Animation>(registry, CHARACTER_RUN_ANIM, DemoResourceTags::GAME);
		animConfig->jumpResourceId = Mani::Resources::load<Mani::Animation>(registry, CHARACTER_JUMP_ANIM, DemoResourceTags::GAME);
	}

	{
		// inputs
		registry.add<Mani::InputUser>(playerId);

		Mani::Inputs::addAction(registry, playerId, ACTION_MOVE);
		Mani::Inputs::bindActionAxis(registry, playerId, ACTION_MOVE, Mani::EInputAxis::Left, Mani::EInputHints::Keyboard_A);
		Mani::Inputs::bindActionAxis(registry, playerId, ACTION_MOVE, Mani::EInputAxis::Right, Mani::EInputHints::Keyboard_D);

		Mani::Inputs::addAction(registry, playerId, ACTION_JUMP, Mani::EInputHints::Keyboard_Space);

		Mani::Inputs::assignAllDevices(registry, playerId);
	}
}

void PlayerSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::ECS::View<Player> view(registry);
	for (const auto [entityId, _] : view)
	{
		registry.deferDestroy(entityId);
	}
}

void PlayerSystem::tick(Mani::ECS::Registry& registry)
{
	Mani::ECS::View<Player, Movement, Mani::InputUser> view(registry);
	for (const auto [entityId, player, movement, inputUser] : view)
	{
		// move
		const Mani::InputAction& move = Mani::Inputs::getAction(registry, entityId, ACTION_MOVE);
		movement.force += move.xyz().normalize() * (movement.isFalling ? AIR_MOVE_FORCE : MOVE_FORCE);
		
		// jump
		const Mani::InputAction& jump = Mani::Inputs::getAction(registry, entityId, ACTION_JUMP);
		if (jump.pressed() && !movement.isFalling)
		{
			movement.force += Mani::VEC3F::UP * JUMP_FORCE;
		}
	}
}
