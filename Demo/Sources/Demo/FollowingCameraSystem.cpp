#include "FollowingCameraSystem.h"

#include <Core/ManiMaths.h>
#include <Core/TimeSystem.h>

#include <Camera/CameraSystem.h>

#include <Demo/Player.h>
#include <Demo/PlayerSystem.h>
#include <Demo/Movement.h>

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
};

void FollowingCameraSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<Mani::CameraSystem>();
	world.initializeDependency<PlayerSystem>();

	Mani::ECS::View<Player> playerView(registry);
	const Mani::ECS::EntityId playerId = playerView.first();
	MANI_ASSERT(registry.isValid(playerId), "Player id should be valid");

	Mani::ECS::EntityId cameraId = Mani::CameraStatics::getMainCameraId(registry);
	registry.add<FollowingCamera>(cameraId, playerId);
}

void FollowingCameraSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::ECS::EntityId cameraId = Mani::CameraStatics::getMainCameraId(registry);
	registry.remove<FollowingCamera>(cameraId);
}

void FollowingCameraSystem::tick(Mani::ECS::Registry& registry)
{
	const Mani::Time& time = *registry.getSingle<Mani::Time>();
	Mani::ECS::View<FollowingCamera, Mani::Position> view(registry);
	for (const auto entityId : view)
	{
		const FollowingCamera& followingCamera = registry.getRef<FollowingCamera>(entityId);
		Mani::Position& cameraPosition = registry.getRef<Mani::Position>(entityId);
		if (!registry.isValid(followingCamera.targetId))
		{
			// player might have been destroyed because of a game over
			continue;
		}

		const Mani::Position& targetPosition = registry.getRef<Mani::Position>(followingCamera.targetId);
		const Movement& movement = registry.getRef<Movement>(followingCamera.targetId);
		const float xVelocity = movement.force.normalize().x;
		Mani::Vec3f target = targetPosition.value;
		target.x += xVelocity * X_OFFSET;
		target.y += Y_OFFSET;
		target.y = Mani::Math::clamp(target.y, MINIMUM_Y, MAXIMUM_Y);
		target.z = cameraPosition.value.z;

		const Mani::Vec3f delta = target - cameraPosition.value;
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

		cameraPosition.value += delta.normalize() * speed * time.delta;
	}
}
