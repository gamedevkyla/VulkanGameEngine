#pragma once

#include "Engine/Core/EBR/Graphics/GraphicsEngine.h"
#include "Engine/Core/EBR/Datatypes/ApplicationInfo.h"
#include <optional>
#include <vulkan/vulkan.h>
#include <vector>
#include <memory_resource>

namespace DAF
{
        /// @brief An engine for interacting and using vulkan functionality for rendering
        class VulkanEngine : public EBR::GraphicsEngine
        {
        public:
                /// @brief Constructor
                /// @param appInfo Provides information about client's application
                /// @param extensions Extensions to enable, will skip unavilable extensions
                VulkanEngine(EBR::ApplicationInfo appInfo,
                             std::optional<std::pmr::vector<const char *>> extensions = std::nullopt,
                             std::optional<std::pmr::vector<const char *>> layers = std::nullopt);

                /// @brief Initializes required vulkan code
                /// @return  Indication of success of vulkan initialization
                bool initialize() override;

                /// @brief Deletes Vulkan resources
                virtual void cleanUp() override;

        private:
                //************************************
                // MEMBER METHODS
                // ***********************************
                /**
                 * @brief Get the extensions
                 * An extension allows us to logically enable a vulkan feature. No extension is
                 * requried, but for certain functionality like rendering, you'll need to enable
                 * an extension to do so.
                 * @return std::pmr::vector<std::pmr::string>
                 */
                std::pmr::vector<std::pmr::string> getSupportedExtensions();

                /**
                 * @brief Get the layers
                 * An layer is an optional component that augments the Vulkan system
                 * @return std::pmr::vector<std::pmr::string>
                 */
                std::pmr::vector<std::pmr::string> getSupportedLayers();

                /// @brief Creates the VkInstance, which is responsible for tracking the state.
                /// @return Indication of success of Vulkan instance creation
                bool createInstance();

                /// @brief Creates a logical device from the first graphical device found
                /// @return Indication of success of Vulkan logical device creation
                bool createGraphicalLogicalDevice();

                /// @brief Initializes infomormation about the application to provide to Vulkan
                /// @param info Reference to the info to initialize
                void initializeAppInfo(VkApplicationInfo &info);

                /// @brief Layers are used to modify existing behavior of Vulkan. Layers generally
                // intercept all or part of Vulkan and add functionality such as logging, tracing,
                // providing diagnostics, profiling, and so on.
                /// @param instanceInfo The vulkan instance information
                /// @return Indication of success if all the requested layers are found
                bool enableLayers(VkInstanceCreateInfo &instanceInfo);

                /// @brief Extensions are used by Vulkan to enable new functionallity.
                /// @param instanceInfo The vulkan instance information
                /// @return  Indication of success if all the requested extensions are found
                bool enableExtensions(VkInstanceCreateInfo &instanceInfo);

                //************************************
                // MEMBER VARIABLES
                // ***********************************
                /// @brief Basic information about the client's application
                EBR::ApplicationInfo mAppInfo;

                /// @brief A list of extensions to enable
                std::pmr::vector<const char *> m_VkExtensions;

                /// @brief A list of extensions to enable
                std::pmr::vector<const char *> m_VkLayers;

                /// @brief Used by Vulkan to track the state of the applicaiton
                VkInstance m_VkInstance;

                /// @brief Used for operations dealing with the logical device(GPU)
                VkDevice m_VkLogicalDevice;
        };
}