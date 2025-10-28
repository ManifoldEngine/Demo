#include "GameSystem.h"

#include <Core/TimeSystem.h>

#include <Camera/Camera.h>
#include <Camera/CameraSystem.h>

#include <Inputs/InputSystem.h>

#include <OpenGL/Resources/OpenGLClearColor.h>

#include <Sprite/SpriteSystem.h>

#include <Demo/PlayerSystem.h>
#include <Demo/MovementSystem.h>
#include <Demo/GravitySystem.h>
#include <Demo/CollistionSystem.h>
#include <Demo/SpriteDirectionSystem.h>
#include <Demo/LevelSystem.h>
#include <Demo/FollowingCameraSystem.h>

using GameSystemsSet = Mani::TypeList<
	Mani::TimeSystem,
	Mani::SpriteSystem,
	Mani::InputSystem,
	MovementSystem,
	GravitySystem,
	CollisionSystem,
	SpriteDirectionSystem,
	LevelSystem,
	PlayerSystem,
	FollowingCameraSystem
>;

constexpr Mani::Vec4f CLEAR_COLOR = Mani::Vec4f{ 93.f / 255.f, 152.f / 255.f, 141.f / 255.f, 1.0f };

void GameSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<Mani::CameraSystem>();

	Mani::OpenGLClearColor& clearColor = *registry.getSingle<Mani::OpenGLClearColor>();
	clearColor.color = CLEAR_COLOR;

	Mani::ECS::EntityId cameraId = Mani::CameraStatics::createMainCamera(registry);

	Mani::Camera& camera = registry.getRef<Mani::Camera>(cameraId);
	camera.mode = Mani::ECameraMode::Orthographic;
	
	camera.useVirtualResolution = true;
	camera.pixelsPerUnit = 64;
	camera.virtualWidth = 1280.f;
	camera.virtualHeight = 720.f;

	world.createSystems(GameSystemsSet{});

//	Mani::Resources::load<Mani::Sprite>(registry, "Demo/Assets/Textures/Characters/character000.sprite", Mani::GLOBAL_RESOURCE_TAG);
}

void GameSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.destroySystems(GameSystemsSet{});
}
