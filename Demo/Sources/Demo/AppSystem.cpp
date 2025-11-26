#include "AppSystem.h"

#include <Core/FileSystem.h>
#include <Core/TimeSystem.h>

#include <Animation/AnimationSystem.h>

#include <Camera/Camera.h>
#include <Camera/CameraSystem.h>

#include <Inputs/InputSystem.h>
#include <Inputs/Inputs.h>

#include <Sprite/SpriteSystem.h>

#include <Resources/Resources.h>

#include <UI/UISystem.h>

#include <OpenGL/Resources/OpenGLClearColor.h>

#include <FMod/FMod.h>
#include <FMod/Resources/FModSound.h>

#include <Resources/Resources.h>

#include <RenderAPI/Texture.h>
#include <Sprite/Sprite.h>

#include <Demo/GameSystem.h>
#include <Demo/Render/RendererUI.h>

constexpr Mani::Vec4f CLEAR_COLOR = Mani::Vec4f{ 54.f / 255.f, 84.f / 255.f, 125.f / 255.f, 1.0f };

using AppSystemsSet = Mani::TypeList<
	Mani::AnimationSystem,
	Mani::TimeSystem,
	Mani::SpriteSystem,
	Mani::InputSystem,
	Mani::UISystem,
	RendererUISystem
>;

const std::string ACTION_EXIT = "exit";

struct AppExitHandler {};

void AppSystem::onInitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	world.initializeDependency<Mani::CameraSystem>();

	Mani::OpenGLClearColor& clearColor = *registry.getSingle<Mani::OpenGLClearColor>();
	clearColor.color = CLEAR_COLOR;

	const Mani::ECS::EntityId cameraId = Mani::CameraStatics::createMainCamera(registry);

	Mani::Camera& camera = registry.getRef<Mani::Camera>(cameraId);
	camera.mode = Mani::ECameraMode::Orthographic;

	camera.useVirtualResolution = true;
	camera.pixelsPerUnit = 64;
	camera.virtualWidth = 1280.f;
	camera.virtualHeight = 720.f;

	const Mani::ECS::EntityId exitHandlerId = registry.create();
	registry.addMany<AppExitHandler, Mani::InputUser>(exitHandlerId);
	Mani::InputsStatics::addAction(registry, exitHandlerId, ACTION_EXIT, Mani::EInputHints::Keyboard_Escape);
	Mani::InputsStatics::assignAllDevices(registry, exitHandlerId);

	world.createSystems(AppSystemsSet{});

	{
		namespace fs = std::filesystem;
		Mani::FileSystem::foreach(Mani::FileSystem::getProjectPath(), [&] (const fs::path& path, const fs::path& extension)
		{
			if (extension != ".png")
			{
				return;
			}

			Mani::Resources::loadSync<Mani::Texture>(registry, path, Mani::GLOBAL_RESOURCE_TAG);
		});

		Mani::FileSystem::foreach(Mani::FileSystem::getProjectPath(), [&](const fs::path& path, const fs::path& extension)
		{
			if (extension != ".sprite")
			{
				return;
			}

			Mani::Resources::loadSync<Mani::Sprite>(registry, path, Mani::GLOBAL_RESOURCE_TAG);
		});
	}

	Mani::ECS::EntityId musicResourceId = Mani::Resources::loadSync<Mani::FModSound>(registry, "Demo/Assets/SFX/mountain.wav", Mani::GLOBAL_RESOURCE_TAG);
	Mani::ECS::EntityId channelId = Mani::FModStatics::loop(registry, musicResourceId);
	Mani::FModStatics::setVolume(registry, channelId, 0.5f);

	world.createSystem<GameSystem>();
}

void AppSystem::onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world)
{
	Mani::Resources::unloadTag(registry, Mani::GLOBAL_RESOURCE_TAG);

	world.destroySystem<GameSystem>();
	world.destroySystems(AppSystemsSet{});
}

void AppSystem::tick(Mani::ECS::Registry& registry)
{
	Mani::ECS::View<AppExitHandler, Mani::InputUser> view(registry);
	const Mani::ECS::EntityId exitHandlerId = view.first();
	MANI_ASSERT(registry.isValid(exitHandlerId), "Something has deleted the exit handler");
	const Mani::InputAction& exit = Mani::InputsStatics::getAction(registry, exitHandlerId, ACTION_EXIT);
	if (exit.pressed())
	{
		Mani::Application::get().stop();
	}
}
