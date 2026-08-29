#include "FollowingCameraSystem.h"

#include <Core/ManiMaths.h>
#include <Core/TimeSystem.h>
#include <Core/Profiling/Profiling.h>

#include <Camera/CameraSystem.h>

#include <Demo/Player.h>
#include <Demo/PlayerSystem.h>
#include <Demo/Movement.h>
#include <Demo/Constants.h>

#include <ManiMaths/Fwd.h>

constexpr float MINIMUM_DISTANCE = 0.f;
constexpr float MAXIMUM_DISTANCE = 1.f;
constexpr float MINIMUM_SPEED = 0.f;
constexpr float MAXIMUM_SPEED = 5.f;

constexpr float Y_OFFSET = 2.75f;
constexpr float X_OFFSET = 1.5f;
constexpr float MAXIMUM_Y = 9.f;
constexpr float MINIMUM_Y = 5.f;

struct FollowingCamera
{
	Mani::ECS::EntityId targetId = Mani::ECS::INVALID_ID;
	float minX = 0.0f;
	float maxX = 0.0f;
};

void FollowingCameraSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<Mani::CameraSystem>();
	world.initializeDependency<PlayerSystem>();

	Mani::ECS::CommandScope cmd(registry);
	for (const auto [entityId, player, position] : Mani::ECS::View<Player, Mani::Position>(registry))
	{
		Mani::ECS::EntityId cameraId = Mani::Cameras::getMainCameraId(registry);
		FollowingCamera& followingCam = cmd.add<FollowingCamera>(cameraId);

		Mani::Ref<Mani::Position> camPosition = registry.get<Mani::Position>(cameraId);
		Mani::Ref<Mani::Camera> camera = registry.get<Mani::Camera>(cameraId);

		camPosition->x = position.x;
		camPosition->y = position.y;

		followingCam.targetId = entityId;
		followingCam.minX = camPosition->x;
		const float screenWidthInWorldUnits = camera->width / camera->pixelsPerUnit;
		followingCam.maxX = Metrics::TILE_SIZE.x * Gameplay::TERRAIN_WIDTH - screenWidthInWorldUnits * .5f;
		break;
	}
}

void FollowingCameraSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::ECS::EntityId cameraId = Mani::Cameras::getMainCameraId(registry);
	registry.remove<FollowingCamera>(cameraId);
}

void FollowingCameraSystem::tick(Mani::ECS::Registry& registry)
{
	MANI_TIME_SCOPE("FollowingCameraSystem_tick");

	const Mani::Time& time = *registry.getSingle<Mani::Time>();
	Mani::ECS::View<FollowingCamera, Mani::Position> view(registry);
	for (const auto [entityId, followingCamera, cameraPosition]: view)
	{
		if (!registry.isValid(followingCamera.targetId))
		{
			// player might have been destroyed because of a game over
			continue;
		}

		Mani::Ref<Mani::Position> targetPosition = registry.get<Mani::Position>(followingCamera.targetId);
		Mani::Ref<Movement> movement = registry.get<Movement>(followingCamera.targetId);
		const float movementDirection = movement->force.normalize().x;
		Mani::Vec3f target = *targetPosition;
		target.x += movementDirection * X_OFFSET;
		target.y += Y_OFFSET;

		target.x = Mani::Math::clamp(target.x, followingCamera.minX, followingCamera.maxX);
		target.y = Mani::Math::clamp(target.y, MINIMUM_Y, MAXIMUM_Y);
		target.z = cameraPosition.z;

		const Mani::Vec3f delta = target - cameraPosition;
		const float length = delta.length();
		if (length <= .1f)
		{
			return;
		}

		const float speed = Mani::mapRanges(
			length,
			MINIMUM_DISTANCE,
			MAXIMUM_DISTANCE,
			MINIMUM_SPEED,
			MAXIMUM_SPEED
		);

		cameraPosition += delta.normalize() * speed * time.delta;
	}
}
