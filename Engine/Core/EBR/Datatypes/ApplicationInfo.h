#pragma once

#include <memory_resource>
#include <string>
#include <cstdint>

namespace EBR
{
    /// @brief Provides the engine with information about the application.
    class ApplicationInfo
    {
    public:
        std::pmr::string applicationName;
        uint32_t applicationVersionMajor;
        uint32_t applicationVersionMinor;
        uint32_t applicationVersionPatch;
    };
}