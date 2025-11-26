#include "PlayerSystem.h"

#include <Resources/Resources.h>

#include <Animation/Animation.h>

#include <RenderAPI/MeshRendering.h>
#include <RenderAPI/Shader.h>
#include <RenderAPI/Colors.h>

#include <Sprite/Sprite.h>

#include <Inputs/Inputs.h>
#include <Inputs/InputSystem.h>
#include <OpenGL/Inputs/OpenGLInputSystem.h>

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

constexpr std::string_view CHARACTER_TEXTURE = "Demo/Assets/Textures/Characters/character046.sprite";

constexpr std::string_view CHARACTER_IDLE_ANIM = "Demo/Assets/Animations/player_idle.json";
constexpr std::string_view CHARACTER_RUN_ANIM = "Demo/Assets/Animations/player_run.json";
constexpr std::string_view CHARACTER_JUMP_ANIM = "Demo/Assets/Animations/player_jump.json";

constexpr float MOVE_FORCE = 20.f;
constexpr float AIR_MOVE_FORCE = 7.f;
constexpr float JUMP_FORCE = 600.f;

constexpr Mani::Vec3f SPAWN_POSITION = Mani::Vec3f{ 10.f, 10.f, 0.f };

void PlayerSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<Mani::InputSystem>();
	world.initializeDependency<Mani::OpenGLInputSystem>();

	Mani::ECS::EntityId playerId = registry.create();
	Mani::Transform::addTransform(registry, playerId);
	registry.getRef<Mani::Position>(playerId).value = SPAWN_POSITION;
	registry.add<Player>(playerId);
	registry.add<Movement>(playerId);
	registry.add<MovementSFX>(playerId);

	{
		// visuals
		Mani::MeshRendering& rendering = *registry.add<Mani::MeshRendering>(playerId);
		Mani::Resources::loadSync<Mani::Sprite>(registry, CHARACTER_TEXTURE, DemoResourceTags::GAME);
		Mani::SpriteStatics::loadAsyncAndAddSprite(registry, playerId, CHARACTER_TEXTURE, ShaderPaths::SPRITE, DemoResourceTags::GAME);
		rendering.shaderParameters[Mani::ShaderNames::MANI_COLOR] = Mani::Colors::WHITE;

		Mani::Animator& animator = *registry.add<Mani::Animator>(playerId);
		animator.playRate = 1.f / 24.f;
		registry.add<AnimState>(playerId);
		AnimConfig& animConfig = *registry.add<AnimConfig>(playerId);
		animConfig.idleResourceId = Mani::Resources::load<Mani::Animation>(registry, CHARACTER_IDLE_ANIM, DemoResourceTags::GAME);
		animConfig.runResourceId = Mani::Resources::load<Mani::Animation>(registry, CHARACTER_RUN_ANIM, DemoResourceTags::GAME);
		animConfig.jumpResourceId = Mani::Resources::load<Mani::Animation>(registry, CHARACTER_JUMP_ANIM, DemoResourceTags::GAME);
	}

	{
		// inputs
		registry.add<Mani::InputUser>(playerId);

		Mani::InputsStatics::addAction(registry, playerId, ACTION_MOVE);
		Mani::InputsStatics::bindActionAxis(registry, playerId, ACTION_MOVE, Mani::EInputAxis::Left, Mani::EInputHints::Keyboard_A);
		Mani::InputsStatics::bindActionAxis(registry, playerId, ACTION_MOVE, Mani::EInputAxis::Right, Mani::EInputHints::Keyboard_D);

		Mani::InputsStatics::addAction(registry, playerId, ACTION_JUMP, Mani::EInputHints::Keyboard_Space);

		Mani::InputsStatics::assignAllDevices(registry, playerId);
	}
}

void PlayerSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::ECS::View<Player> view(registry);
	for (const auto entityId : view)
	{
		registry.deferDestroy(entityId);
	}
}

void PlayerSystem::tick(Mani::ECS::Registry& registry)
{
	Mani::ECS::View<Player, Movement, Mani::InputUser> view(registry);
	for (const auto entityId : view)
	{
		// move
		Movement& movement = registry.getRef<Movement>(entityId);
		const Mani::InputAction& move = Mani::InputsStatics::getAction(registry, entityId, ACTION_MOVE);
		movement.force += move.xyz().normalize() * (movement.isFalling ? AIR_MOVE_FORCE : MOVE_FORCE);
		
		// jump
		const Mani::InputAction& jump = Mani::InputsStatics::getAction(registry, entityId, ACTION_JUMP);
		if (jump.pressed() && !movement.isFalling)
		{
			movement.force += Mani::VEC3F::UP * JUMP_FORCE;
		}
	}
}
