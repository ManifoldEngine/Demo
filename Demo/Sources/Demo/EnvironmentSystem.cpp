#include "EnvironmentSystem.h"

#include <Camera/Camera.h>

#include <RenderAPI/MeshRendering.h>
#include <RenderAPI/Shader.h>
#include <RenderAPI/Colors.h>

#include <Sprite/Sprite.h>
#include <Demo/Constants.h>

constexpr std::string_view BACKGROUND_SPRITE = "Demo/Assets/Textures/Background.sprite";
constexpr std::string_view BACKGROUND2_SPRITE = "Demo/Assets/Textures/Background2.sprite";
constexpr std::string_view BACKGROUND3_SPRITE = "Demo/Assets/Textures/mountains.sprite";
constexpr std::string_view FOREGROUND_SPRITE = "Demo/Assets/Textures/Foreground.sprite";

struct Environement {};
struct Parallax 
{
	float factor = 0.05f;
};

void EnvironmentSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	{
		// foreground
		const auto entityId = registry.create();
		auto [position, rotation, scale] = Mani::Transform::addTransform(registry, entityId);
		position.value = Mani::VEC3F::BACK * Z::BACKGROUND;
		// 5000px / 16(tpwu) * 0.5f;
		position.value.x = 156.f;
		Mani::MeshRendering& rendering = *registry.add<Mani::MeshRendering>(entityId);
		registry.add<Environement>(entityId);
		Mani::SpriteStatics::loadAsyncAndAddSprite(registry, entityId, FOREGROUND_SPRITE, ShaderPaths::SPRITE, DemoResourceTags::GAME);
		rendering.shaderParameters[Mani::ShaderNames::MANI_COLOR] = Mani::Colors::WHITE;
	}

	{
		// background
		const auto entityId = registry.create();
		auto [position, rotation, scale] = Mani::Transform::addTransform(registry, entityId);
		position.value = Mani::VEC3F::FORWARD * Z::BACKGROUND;
		// 5000px / 16(tpwu) * 0.5f;
		position.value.x = 156.f;
		Mani::MeshRendering& rendering = *registry.add<Mani::MeshRendering>(entityId);
		registry.add<Environement>(entityId);
		Mani::SpriteStatics::loadAsyncAndAddSprite(registry, entityId, BACKGROUND_SPRITE, ShaderPaths::SPRITE, DemoResourceTags::GAME);
		rendering.shaderParameters[Mani::ShaderNames::MANI_COLOR] = Mani::Colors::WHITE;
	}

	{
		// parallax background
		const auto entityId = registry.create();
		auto [position, rotation, scale] = Mani::Transform::addTransform(registry, entityId);
		position.value = Mani::VEC3F::FORWARD * Z::BACKGROUND * 2;
		// 5000px / 16(tpwu) * 0.5f;
		position.value.x = 156.f;
		Mani::MeshRendering& rendering = *registry.add<Mani::MeshRendering>(entityId);
		registry.addMany<Environement>(entityId);
		registry.add<Parallax>(entityId, 0.05f);
		Mani::SpriteStatics::loadAsyncAndAddSprite(registry, entityId, BACKGROUND2_SPRITE, ShaderPaths::SPRITE, DemoResourceTags::GAME);
		rendering.shaderParameters[Mani::ShaderNames::MANI_COLOR] = Mani::Vec4f{ .4f, .4f, .4f, 0.30f };
	}

	{
		// parallax background
		const auto entityId = registry.create();
		auto [position, rotation, scale] = Mani::Transform::addTransform(registry, entityId);
		position.value = Mani::VEC3F::FORWARD * Z::BACKGROUND * 3;
		// 5000px / 16(tpwu) * 0.5f;
		position.value.x = 156.f;
		Mani::MeshRendering& rendering = *registry.add<Mani::MeshRendering>(entityId);
		registry.add<Environement>(entityId);
		registry.add<Parallax>(entityId, 0.01f);
		Mani::SpriteStatics::loadAsyncAndAddSprite(registry, entityId, BACKGROUND3_SPRITE, ShaderPaths::SPRITE, DemoResourceTags::GAME);
		rendering.shaderParameters[Mani::ShaderNames::MANI_COLOR] = Mani::Vec4f{ 1.f, 1.f, 1.f, 0.65f };
	}
}

void EnvironmentSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::ECS::View<Environement> view(registry);
	for (const auto entityId : view)
	{
		registry.deferDestroy(entityId);
	}
}

void EnvironmentSystem::tick(Mani::ECS::Registry& registry)
{
	const auto cameraId = Mani::CameraStatics::getMainCameraId(registry);
	const Mani::Position& cameraPos = registry.getRef<Mani::Position>(cameraId);

	Mani::ECS::View<Parallax, Mani::Position> view(registry);
	for (const auto entityId : view)
	{
		Mani::Position& position = registry.getRef<Mani::Position>(entityId);
		const Parallax& parallax = registry.getRef<Parallax>(entityId);
		position.value.x = 156.f - cameraPos.value.x * parallax.factor;
	}
}
