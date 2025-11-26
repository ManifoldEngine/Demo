#include <Core/CoreFwd.h>

#include <OpenGL/OpenGLSystem.h>
#include <OpenGL/OpenGL3DRenderer.h>

#include <FMod/FModSystem.h>

#if MANI_DEBUG
#include <ManImGui/ManImGuiSystem.h>
#endif

#include <Demo/AppSystem.h>
          
#if !MANI_CONSOLE_APP && MANI_WINDOWS
#include <windows.h>
#endif

#if MANI_CONSOLE_APP
int main(int argc, char** argv)
#else
int WinMain(
    _In_        HINSTANCE   hInstance, 
    _In_opt_    HINSTANCE   hPrevInstance, 
    _In_        LPSTR       lpCmdLine, 
    _In_        int         nShowCmd
)
#endif
{
    Mani::Application app;
    Mani::World& world = app.getWorld();
    world.createSystem<Mani::OpenGLSystem>()            // window
         .createSystem<Mani::OpenGL3DRendererSystem>()  // rendering
         .createSystem<Mani::FModSystem>()              // sound
#if MANI_DEBUG
         .createSystem<Mani::ManImGuiSystem>()
#endif
         .createSystem<AppSystem>();

    app.run();

    return EXIT_SUCCESS;
}