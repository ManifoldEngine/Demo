#pragma once

#include <Core/CoreFwd.h>

class GameSystem : public Mani::ECS::System
{
public:
    virtual std::string_view getName() const override { return "GameSystem"; }
    virtual bool shouldTick(const Mani::ECS::Registry& registry) const override { return false; }
    
protected:
    virtual void onInitialize(Mani::ECS::Registry& registry, Mani::World& world) override;
    virtual void onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world) override;
};