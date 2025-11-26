#pragma once

#include <Core/CoreFwd.h>

class FollowingCameraSystem : public Mani::ECS::System
{
public:
    virtual std::string_view getName() const override { return "FollowingCameraSystem"; }
    virtual bool shouldTick(const Mani::ECS::Registry& registry) const override { return true; }

    virtual void tick(Mani::ECS::Registry& registry) override;

protected:
    virtual void onInitialize(Mani::ECS::Registry& registry, Mani::World& world) override;
    virtual void onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world) override;
};