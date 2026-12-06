#pragma once

#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Systems/Time/Types.hpp"
#include <filesystem>
namespace Kotoba{

       /*
        * Defines the available window configuration flags
        * Flags can be combined using the bitwise OR operator
        * Each flag represents an independent window property
        */

     enum class WindowFlag : u32{

        None = 0,// No window flags enabled
        Fullscreen = 1 << 0,// Creates the window in fullscreen mode
        Resizable = 1 << 1, // Allows the window to be resized by the user
        Undecorated = 1 << 2,// Removes the window decorations and title bar
        Hidden = 1 << 3, // Creates the window hidden
        Minimized = 1 << 4, // Creates the window minimized
        Maximized = 1 << 5,// Creates the window maximized
        Unfocused = 1 << 6,// Creates the window without focusing it
        Topmost = 1 << 7,// Keeps the window above other windows
        AlwaysRun = 1 << 8,// Continues running even when the window is not focused
        Transparent = 1 << 9,// Enables window transparency
        HighDPI = 1 << 10,// Enables high-DPI support
        VSync = 1 << 11,// Enables vertical synchronization
        MSAA4X = 1 << 12,// Enables 4x multisample anti-aliasing
        Interlaced = 1 << 13// Enables interlaced display mode
    };

       /*
        * Stores the configuration parameters used to create a Window
        * Provides default values for all configurable window properties
        */

    struct WindowConfig{

        std::filesystem::path icon{};// Filesystem path to the window icon
        std::string title{"Window"};// Window title displayed in the title bar
        Vec2i dimensions{1280, 720};// Initial window dimensions in pixels
        Vec2i position{0,0};// Initial window position on the screen
        u32 targetFPS{60};// Target framerate in frames per second
        WindowFlag flags{WindowFlag::None};// Window configuration flags
    };

    struct RenderConfig{
    
        Vec2i baseResolution{1920, 1080};
    };

    struct SceneConfig{

        std::string initialScene{};
        bool autoSwapOnCreation{false};
        bool destroyPreviousOnSwap{true};
    };
}