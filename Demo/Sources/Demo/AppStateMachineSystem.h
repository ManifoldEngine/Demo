#pragma once

#pragma once

#include <Core/CoreFwd.h>

class AppStateMachineSystem: public Mani::ECS::SystemT<AppStateMachineSystem, Mani::ETick::Enabled>
{
    virtual Mani::ETickGroup getTickGroup() const override { return Mani::ETickGroup::PreUpdate; }

    virtual void onInitialize(Mani::ECS::Registry& registry, Mani::World& world) override;
    virtual void onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world) override;

    virtual void tick(Mani::ECS::Registry& registry) override;
};