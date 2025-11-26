#include "RendererUI.h"

#include <Core/Debug/Profiling.h>

#include <OpenGL/Render/OpenGLRenderSystem.h>
#include <OpenGL/Render/OpenGLCommand.h>
#include <OpenGL/Render/OpenGLRenderContext.h>

#include <OpenGL/Resources/OpenGLVertexArray.h>
#include <OpenGL/Resources/OpenGLShader.h>

#include <Resources/ResourceSystem.h>
#include <RenderAPI/Primitives.h>
#include <RenderAPI/Shader.h>
#include <UI/UI.h>

#include <GLFW/glfw3.h>

#include <variant>

using namespace Mani;

int RendererUI::getId() const
{
    return Mani::UI::Constants::RENDERER_ID;
}

void RendererUI::onBegin(Mani::OpenGLRenderContext& context)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void RendererUI::render(const OpenGLCommand& command, OpenGLRenderContext& context)
{
    MANI_TIME_SCOPE("RendererUI_render");

    MANI_ASSERT(command.vao != nullptr, "Resource was unloaded unexpectedly.");
    MANI_ASSERT(command.shader != nullptr, "Resource was unloaded unexpectedly.");

    const Mat4f& model = command.model;
    Mat4f projection = Mani::MAT4F::IDENTITY;
    if (const Mani::ShaderType* value = context.renderContext.shaderParameters.find(Mani::UI::ShaderNames::MANI_UI_PROJECTION))
    {
        projection = std::get<Mat4f>(*value);
    }

    const OpenGLVertexArray& vao = *command.vao;
    const OpenGLShader& shader = *command.shader;

    shader.use();
    shader.setFloatMatrix4(Mani::ShaderNames::MANI_MODEL, &(model._00));
    shader.setFloatMatrix4(Mani::ShaderNames::MANI_PROJECTION, &(projection._00));

    for (const auto& [key, value] : command.customParamaters)
    {
        shader.setShaderType(key, value);
    }

    int textureIndex = 0;
    for (auto& [key, texture] : command.textures)
    {
        MANI_ASSERT(texture != nullptr, "Binding null texture.");
        texture->bind(textureIndex);
        shader.setTextureSlot(key, textureIndex);
        textureIndex++;
    }

    vao.bind();
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(vao.getIndexBuffer().getStrideCount()), GL_UNSIGNED_INT, nullptr);

    for (auto& [_, texture] : command.textures)
    {
        MANI_ASSERT(texture != nullptr, "Unbinding null texture.");
        texture->unbind();
    }
}

void RendererUI::onEnd(Mani::OpenGLRenderContext& context)
{
    glDisable(GL_BLEND);
}

void RendererUISystem::onInitialize(ECS::Registry& registry, World& world)
{
    world.initializeDependency<OpenGLRenderSystem>();
    OpenGL::registerRenderer(registry, &renderer);
}

void RendererUISystem::onDeinitialize(ECS::Registry& registry, World& world)
{
    OpenGL::unregisterRenderer(registry, &renderer);
}
