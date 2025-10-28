#include "PlayerSystem.h"
#include <Resources/Resources.h>

#include <RenderAPI/MeshRendering.h>
#include <RenderAPI/Shader.h>
#include <RenderAPI/Colors.h>

#include <Sprite/Sprite.h>

#include <Inputs/Inputs.h>
#include <Inputs/InputSystem.h>
#include <OpenGL/Inputs/OpenGLInputSystem.h>

#include <Demo/Constants.h>
#include <Demo/Movement.h>
#include <Demo/Terrain.h>
#include <Demo/Player.h>
#include <Demo/LevelSystem.h>

const std::string ACTION_MOVE = "move";
const std::string ACTION_JUMP = "jump";

constexpr float MOVE_FORCE = 20.f;
constexpr float JUMP_FORCE = 800.f;

constexpr Mani::Vec3f SPAWN_POSITION = Mani::Vec3f{ 10.f, 10.f, 0.f };

void PlayerSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<Mani::InputSystem>();
	world.initializeDependency<Mani::OpenGLInputSystem>();

	Mani::ECS::EntityId playerId = registry.create();
	Mani::Transform::addTransform(registry, playerId);
	registry.getRef<Mani::Position>(playerId).value = SPAWN_POSITION;

	registry.add<Mani::MeshRendering>(playerId);
	Mani::SpriteStatics::loadAsyncAndAddSprite(registry, playerId, "Demo/Assets/Textures/Characters/character046.sprite", ShaderPaths::SPRITE, Mani::GLOBAL_RESOURCE_TAG);

	registry.add<Player>(playerId);
	registry.add<Movement>(playerId);

	registry.add<Mani::InputUser>(playerId);
	Mani::InputsStatics::addAction(registry, playerId, ACTION_MOVE);
	Mani::InputsStatics::bindActionAxis(registry, playerId, ACTION_MOVE, Mani::EInputAxis::Left, Mani::EInputHints::Keyboard_A);
	Mani::InputsStatics::bindActionAxis(registry, playerId, ACTION_MOVE, Mani::EInputAxis::Right, Mani::EInputHints::Keyboard_D);

	Mani::InputsStatics::addAction(registry, playerId, ACTION_JUMP, Mani::EInputHints::Keyboard_Space);

	Mani::ECS::View<Mani::InputDevice> devices(registry);
	for (const auto deviceId : devices)
	{
		Mani::InputsStatics::assignDevice(registry, playerId, deviceId);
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
		Movement& movement = registry.getRef<Movement>(entityId);
		const Mani::InputAction& move = Mani::InputsStatics::getAction(registry, entityId, ACTION_MOVE);
		movement.force += move.xyz().normalize() * MOVE_FORCE;
		
		const Mani::InputAction& jump = Mani::InputsStatics::getAction(registry, entityId, ACTION_JUMP);
		if (jump.pressed() && !movement.isFalling)
		{
			movement.force += Mani::VEC3F::UP * JUMP_FORCE;
		}
	}
}
