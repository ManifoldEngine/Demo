#include "AnimStateSystem.h"

#include <Core/Async/Parallel.h>
#include <Animation/Animation.h>

#include <Demo/AnimConfig.h>
#include <Demo/Movement.h>

constexpr std::string_view LogAnimState = "AnimState";

void onEnter(Mani::ECS::Registry& registry, Mani::ECS::EntityId entityId, AnimState::EState state, const AnimConfig& config)
{
	Mani::Animator& animator = registry.getRef<Mani::Animator>(entityId);
	switch (state)
	{
		case AnimState::EState::Idle:
		{
			MANI_LOG_VERBOSE(LogAnimState, "Entered Idle");
			animator.playRate = 1.f / 12.f;
			Mani::AnimationStatics::play(registry, entityId, config.idleResourceId, Mani::Animator::EPlayMode::Loop);
			break;
		}

		case AnimState::EState::Run:
		{
			MANI_LOG_VERBOSE(LogAnimState, "Entered Run");
			animator.playRate = 1.f / 12.f;
			Mani::AnimationStatics::play(registry, entityId, config.runResourceId, Mani::Animator::EPlayMode::Loop);
			break;
		}

		case AnimState::EState::Jump:
		{
			MANI_LOG_VERBOSE(LogAnimState, "Entered Jump");
			animator.playRate = 1.f / 3.f;
			Mani::AnimationStatics::play(registry, entityId, config.jumpResourceId, Mani::Animator::EPlayMode::OneShot);
			break;
		}

		default: break;
	}
}

AnimState::EState evaluate(Mani::ECS::Registry& registry, Mani::ECS::EntityId entityId, AnimState::EState state, const AnimConfig& config)
{
	const Mani::Animator& animator = registry.getRef<Mani::Animator>(entityId);
	
	const Movement& movement = registry.getRef<Movement>(entityId);
	const float speedSquared = movement.velocity.lengthSquared();

	switch (state)
	{
	case AnimState::EState::Spawned: return AnimState::EState::Idle;

		case AnimState::EState::Idle:
		{
			if (speedSquared > config.runSpeed * config.runSpeed)
			{
				return movement.isFalling ? AnimState::EState::Jump : AnimState::EState::Run;
			}
			return AnimState::EState::Idle;
		}

		case AnimState::EState::Run:
		{
			if (speedSquared > config.runSpeed * config.runSpeed)
			{
				return movement.isFalling ? AnimState::EState::Jump : AnimState::EState::Run;
			}
			return AnimState::EState::Idle;
		}

		case AnimState::EState::Jump:
		{
			if (movement.isFalling) 
			{
				return AnimState::EState::Jump;
			}
			return speedSquared > config.runSpeed * config.runSpeed ? AnimState::EState::Run : AnimState::EState::Idle;
		}

		default: MANI_ASSERT(false, "unsupported state"); return AnimState::EState::Spawned;
	}
}


void AnimStateSystem::tick(Mani::ECS::Registry& registry)
{
	Mani::ECS::View<AnimConfig, Mani::Animator, Movement> view(registry);
	Mani::parallelFor(view, [&](const auto entityId, size_t threadIndex)
	{
		const AnimConfig& animConfig = registry.getRef<AnimConfig>(entityId);
		AnimState& state = registry.getRef<AnimState>(entityId);

		AnimState::EState newState = evaluate(registry, entityId, state.value, animConfig);
		if (newState != state.value)
		{
			onEnter(registry, entityId, newState, animConfig);
			state.value = newState;
		}
	});
}
