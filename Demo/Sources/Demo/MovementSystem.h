#pragma once

#include <Core/CoreFwd.h>

class MovementSystem : public Mani::ECS::System
{
public:
    virtual std::string_view getName() const override { return "MovementSystem"; }
    virtual bool shouldTick(const Mani::ECS::Registry& registry) const override { return true; }
    virtual Mani::ETickGroup getTickGroup() const override { return Mani::ETickGroup::PostUpdate; }

public:
    virtual void tick(Mani::ECS::Registry& registry) override;
};