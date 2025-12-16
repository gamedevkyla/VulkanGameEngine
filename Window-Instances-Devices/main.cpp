
#include <GLFW/glfw3.h>
#include <spdlog/spdlog.h>
#include <glm/glm.hpp>
#include <Engine/Core/DAF/Graphics/VulkanEngine.h>

int main()
{
    // Initializing GLFW
    glfwInit();

    // Telling GLFW that we will not be using the OpenGL API
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    // Creating a window
    GLFWwindow *window = glfwCreateWindow(800, 600, "Window, Instances, Devices", nullptr, nullptr);

    EBR::ApplicationInfo applicationInfo;
    applicationInfo.applicationName = "Window, Instances, Devices";
    applicationInfo.applicationVersionMajor = 1;
    applicationInfo.applicationVersionMinor = 0;
    applicationInfo.applicationVersionPatch = 0;

    std::optional<std::pmr::vector<const char *>> extensions(std::nullopt);

#if __APPLE__
    extensions.emplace({"VK_EXT_metal_surface", "VK_KHR_surface"});
#else
    extensions.emplace({"VK_KHR_surface"});
#endif

    std::optional<std::pmr::vector<const char *>> layers({"VK_LAYER_KHRONOS_validation"});

    std::unique_ptr<EBR::GraphicsEngine> engine =
        std::make_unique<DAF::VulkanEngine>(applicationInfo, extensions, layers);

    if (engine->initialize())
    {
        // While the window is open
        while (!glfwWindowShouldClose(window))
        {
            // Look for events
            glfwPollEvents();
        }
    }

    engine->cleanUp();

    glfwDestroyWindow(window);

    return 0;
}