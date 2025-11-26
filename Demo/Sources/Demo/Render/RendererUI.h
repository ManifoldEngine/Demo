#pragma once

#include <Core/CoreFwd.h>
#include <OpenGL/Render/IOpenGLRenderer.h>

class RendererUI : public Mani::IOpenGLRenderer
{
public:
    // Inherited via IOpenGLRenderer
    int getId() const override;
    virtual void onBegin(Mani::OpenGLRenderContext& context) override;
    virtual void render(const Mani::OpenGLCommand& command, Mani::OpenGLRenderContext& context) override;
    virtual void onEnd(Mani::OpenGLRenderContext& context) override;
};

class RendererUISystem : public Mani::ECS::System
{
public:
    virtual std::string_view getName() const override { return "RendererUISystem"; }
    virtual bool shouldTick(const Mani::ECS::Registry& registry) const override { return false; }

protected:
    virtual void onInitialize(Mani::ECS::Registry& registry, Mani::World& world) override;
    virtual void onDeinitialize(Mani::ECS::Registry& registry, Mani::World& world) override;

    RendererUI renderer;
};