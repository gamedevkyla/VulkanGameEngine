#include "Engine/Core/DAF/Graphics/VulkanEngine.h"
#include <spdlog/spdlog.h>
#include <algorithm>

namespace DAF
{
    VulkanEngine::VulkanEngine(EBR::ApplicationInfo appInfo,
                               std::optional<std::pmr::vector<const char *>> extensions,
                               std::optional<std::pmr::vector<const char *>> layers) : mAppInfo(appInfo),
                                                                                       m_VkExtensions(),
                                                                                       m_VkInstance(VK_NULL_HANDLE)
    {
        if (extensions.has_value())
            m_VkExtensions = extensions.value();
        else
            extensions = {};

        if (layers.has_value())
            m_VkLayers = layers.value();
        else
            m_VkLayers = {};
    }

    bool VulkanEngine::initialize()
    {
        bool success = false;
        spdlog::set_level(spdlog::level::debug);
        spdlog::debug("Vulkan Engine Initialized");

        spdlog::debug("=======================================================");
        auto extensions = getSupportedExtensions();
        spdlog::debug("{} Extensions Available", extensions.size());

        for (const auto &extension : extensions)
            spdlog::debug("Extension: {}", extension);

        spdlog::debug("=======================================================");

        auto layers = getSupportedLayers();
        spdlog::debug("{} Layers Available", layers.size());

        for (const auto &layerName : layers)
            spdlog::debug("Layer: {}", layerName);

        spdlog::debug("=======================================================");

        if (createInstance())
        {
            if (createGraphicalLogicalDevice())
            {
                success = true;
            }
        }
        else
        {
            spdlog::error("Failed to initialize Vulkan instance");
        }

        return success;
    }

    void VulkanEngine::cleanUp()
    {
        vkDeviceWaitIdle(m_VkLogicalDevice);
        vkDestroyDevice(m_VkLogicalDevice, nullptr);
        vkDestroyInstance(m_VkInstance, nullptr);

        m_VkLogicalDevice = VK_NULL_HANDLE;
        m_VkInstance = VK_NULL_HANDLE;
    }

    std::pmr::vector<std::pmr::string> VulkanEngine::getSupportedExtensions()
    {
        std::pmr::vector<std::pmr::string> extensions;
        std::uint32_t count = 0;

        vkEnumerateInstanceExtensionProperties(nullptr, // Setting the layer to nullptr, this will only get vulkan extensions
                                               &count,
                                               nullptr); // Setting extension properties to null since we only want the count.

        // Stores the vulkan extensions
        std::pmr::vector<VkExtensionProperties> extensionDetails(count);

        vkEnumerateInstanceExtensionProperties(nullptr, // Setting the layer to nullptr, this will only get vulkan extensions
                                               &count,
                                               extensionDetails.data()); // Since we have the count, we can get the extensions

        // Store extensions in an agnostic data structure
        for (const auto &extension : extensionDetails)
            extensions.push_back(extension.extensionName);

        return extensions;
    }

    std::pmr::vector<std::pmr::string> VulkanEngine::getSupportedLayers()
    {
        std::pmr::vector<std::pmr::string> layers;
        uint32_t layerCount = 0;

        // Get the number of supported layers
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

        std::pmr::vector<VkLayerProperties> layersDetails(layerCount);

        // Get the layer details
        vkEnumerateInstanceLayerProperties(&layerCount, layersDetails.data());

        for (const auto &properties : layersDetails)
            layers.push_back(properties.layerName);

        return layers;
    }

    bool VulkanEngine::createInstance()
    {
        // Describes the instance that Vulkan will create
        VkInstanceCreateInfo instanceInfo = {};

        // Telling Vulkan the type of structure this is. All structures in the core API and
        // any extension have an assigned structure type enumeration. By inspecting this, vulkan
        // tools, layers, and driviers can determine of the type of structure for validation purposes
        // and for extension use.
        instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        instanceInfo.flags = 0;

        // Information about Vulkan application
        VkApplicationInfo mVkAppInfo = {};
        initializeAppInfo(mVkAppInfo);
        instanceInfo.pApplicationInfo = &mVkAppInfo;

        bool success = false;

        // Enable layers and extensions
        if (enableLayers(instanceInfo) && enableExtensions(instanceInfo))
        {
            // Create the actual instance
            success = (vkCreateInstance(&instanceInfo,
                                        nullptr, // Use internal vulkan memory allocator.
                                        &m_VkInstance) == VK_SUCCESS);
        }

        return success;
    }

    bool VulkanEngine::createGraphicalLogicalDevice()
    {
        bool success = false;
        std::uint32_t deviceCount = 0;

        // Get physical device count
        if (vkEnumeratePhysicalDevices(m_VkInstance, &deviceCount, nullptr) == VK_SUCCESS)
        {
            // The physical devices that Vulkan has access to. They are used to create
            // logical devices and to query capabilities.
            std::pmr::vector<VkPhysicalDevice> deviceInstances(deviceCount);
            vkEnumeratePhysicalDevices(m_VkInstance, &deviceCount, deviceInstances.data());
            spdlog::debug("{} Devices Available", deviceCount);

            // Store device details
            std::pmr::vector<VkPhysicalDeviceProperties> deviceProperties(deviceCount);
            std::pmr::vector<VkPhysicalDeviceFeatures> deviceFeatures(deviceCount);
            // Contains the properties of both the device’s heaps and its supported memory types.
            std::pmr::vector<VkPhysicalDeviceMemoryProperties> deviceMemoryProperties(deviceCount);

            for (std::int32_t deviceIndex = 0; deviceIndex < deviceCount; ++deviceIndex)
            {
                vkGetPhysicalDeviceProperties(deviceInstances[deviceIndex], &deviceProperties[deviceIndex]);
                spdlog::debug("Device: {}", deviceProperties[deviceIndex].deviceName);
            }

            // Get information to create a device
            std::pmr::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
            std::int32_t chosenDeviceIndex = -1;
            std::int32_t graphicsFamilyIndex = -1;

            // Iterate over all devices
            for (std::int32_t deviceIndex = 0; (deviceIndex < deviceCount) && (chosenDeviceIndex == -1); ++deviceIndex)
            {
                auto &deviceInstance = deviceInstances[deviceIndex];

                // Vulkan devices execute work that is submitted to queues. Each device will have one
                // or more queues, and each of those queues will belong to one of the device’s queue
                // families. A queue family is a group of queues that have identical capabilities but
                // are able to run in parallel. The number of queue families, the capabilities of each
                // family, and the number of queues belonging to each family are all properties of the
                // physical device.
                std::uint32_t queueFamilyCount = 0;
                vkGetPhysicalDeviceQueueFamilyProperties(deviceInstance,
                                                         &queueFamilyCount,
                                                         nullptr);

                std::pmr::vector<VkQueueFamilyProperties> deviceQueueFamilyProperties(queueFamilyCount);
                vkGetPhysicalDeviceQueueFamilyProperties(deviceInstance,
                                                         &queueFamilyCount,
                                                         deviceQueueFamilyProperties.data());

                // Get the information about the device
                const auto &properties = deviceProperties[deviceIndex];

                // If the device is a dedicated GPU
                if ((properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) ||
                    (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU))
                {
                    // Use this device, since it is a GPU
                    chosenDeviceIndex = deviceIndex;

                    // Determine which queue represents the graphics family.
                    for (std::int32_t queueIndex = 0; queueIndex < deviceQueueFamilyProperties.size(); ++queueIndex)
                    {
                        // If a graphics family is found.
                        if ((deviceQueueFamilyProperties[queueIndex].queueFlags & VK_QUEUE_GRAPHICS_BIT))
                            graphicsFamilyIndex = queueIndex;
                    }
                }
            }

            // Create the logical device if the GPU was found
            if (graphicsFamilyIndex > -1)
            {
                assert(chosenDeviceIndex >= 0);

                spdlog::info("Chosen Device: {}", deviceProperties[chosenDeviceIndex].deviceName);

                auto &deviceInstance = deviceInstances[chosenDeviceIndex];

                // Show device extensions
                std::uint32_t extensionCount = 0;
                vkEnumerateDeviceExtensionProperties(deviceInstance,
                                                     nullptr, &extensionCount, nullptr);

                std::pmr::vector<VkExtensionProperties> supportedExtensions(extensionCount);
                vkEnumerateDeviceExtensionProperties(deviceInstance,
                                                     nullptr, &extensionCount, supportedExtensions.data());

                spdlog::debug("Selected Device Extensions");

                for (const auto &properties : supportedExtensions)
                {
                    spdlog::debug("Device Extension: {}", properties.extensionName);
                }

                // Instatiate a queue for the graphics family.
                float queuePriority = 1.0f;
                VkDeviceQueueCreateInfo queueCreateInfo = {};
                queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
                queueCreateInfo.queueCount = 1;
                queueCreateInfo.queueFamilyIndex = static_cast<std::uint32_t>(graphicsFamilyIndex);
                queueCreateInfo.pQueuePriorities = &queuePriority;

                // Set the queues on the device info.
                VkDeviceCreateInfo deviceCreateInfo = {};
                deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
                deviceCreateInfo.queueCreateInfoCount = 1;
                deviceCreateInfo.pQueueCreateInfos = &queueCreateInfo;

                success = vkCreateDevice(deviceInstance,
                                         &deviceCreateInfo,
                                         nullptr,
                                         &m_VkLogicalDevice) == VK_SUCCESS;
            }
            else
            {
                spdlog::error("No suitable graphical device found.");
            }
        }
        spdlog::debug("=======================================================");
        return success;
    }

    void VulkanEngine::initializeAppInfo(VkApplicationInfo &info)
    {
        // This gives Vulkan information about the application, not required, but important
        // in a well behaved application
        info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        info.applicationVersion = VK_MAKE_API_VERSION(0,
                                                      mAppInfo.applicationVersionMajor,
                                                      mAppInfo.applicationVersionMinor,
                                                      mAppInfo.applicationVersionPatch);
        info.pApplicationName = mAppInfo.applicationName.c_str();
        info.pEngineName = "Vulkan Engine";
        info.engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);

        // Setting to the lowest possible version of Vulkan to allow  devices with other versions
        // to use the software. 1.3.0 is used for macos
        info.apiVersion = VK_API_VERSION_1_3;
    }

    bool VulkanEngine::enableLayers(VkInstanceCreateInfo &instanceInfo)
    {
        bool requestedLayersFound = true;

        // Store all of the supported layers
        std::pmr::vector<std::pmr::string> supportedLayers = getSupportedLayers();

        // Ensure the user has all her requested layers.
        for (const auto &layer : m_VkLayers)
        {
            if (std::find(supportedLayers.begin(), supportedLayers.end(), layer) == supportedLayers.end())
            {
                spdlog::error("Could not find {} layer", layer);
                requestedLayersFound = false;
            }
        }

        //  set layers info on the Vulkan instance.
        if (requestedLayersFound)
        {
            instanceInfo.enabledLayerCount = m_VkLayers.size();
            instanceInfo.ppEnabledLayerNames = m_VkLayers.data();
        }

        return requestedLayersFound;
    }

    bool VulkanEngine::enableExtensions(VkInstanceCreateInfo &instanceInfo)
    {
        bool requestedExtensionsFound = true;

        // Store all of the supported layers
        auto supportedExtensions = getSupportedExtensions();

        // Ensure the user has all her requested extensions.
        for (const auto &extension : m_VkExtensions)
        {
            if (std::find(supportedExtensions.begin(), supportedExtensions.end(), extension) == supportedExtensions.end())
            {
                spdlog::error("Could not find {} extension", extension);
                requestedExtensionsFound = false;
            }
        }

        //  set extensions info on the Vulkan instance.
        if (requestedExtensionsFound)
        {
            instanceInfo.enabledExtensionCount = m_VkExtensions.size();
            instanceInfo.ppEnabledExtensionNames = m_VkExtensions.data();
        }

        return requestedExtensionsFound;
    }
}