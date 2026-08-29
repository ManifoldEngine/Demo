#pragma once

#include <Core/CoreFwd.h>

class AppSystem : public Mani::ECS::SystemT<AppSystem, Mani::ETick::Disabled>
{
    virtual void onInitialize(Mani::ECS::Registry& registry, Mani::World& world) override;
    virtual void onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world) override;
};