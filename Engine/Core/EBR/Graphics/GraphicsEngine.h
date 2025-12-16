#pragma once

namespace EBR
{
    /// @brief Descibes a rendering engine
    class GraphicsEngine
    {
    public:
        /// @brief Initialize the graphics engine
        /// @return Indicates if the initialize of the engine was succssful
        virtual bool initialize() = 0;

        /// @brief Deletes all resources allocated by the engine
        virtual void cleanUp() = 0;

        virtual ~GraphicsEngine() = default;
    };
}