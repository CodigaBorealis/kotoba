#pragma once
#include <memory>
#include <string>
#include <filesystem>
#include "Kotoba/Core/Config.hpp"
#include "Kotoba/Math/Vec.hpp"
#include "Kotoba/Core/Types.hpp"

namespace Kotoba{
   /*
    * Represents a window managed by the Kotoba engine
    * Provides window configuration, state management and manipulation functionality
    * Uses a private implementation to hide internal platform-specific details
    * Window instances cannot be copied or moved
    * Only one instance can be alive at a time
    */

    class Window{

        public:

        Window() = delete;
        explicit Window(const WindowConfig& config);
        
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

        /*
        * Checks whether the window is currently open
        * Returns true if the window is open, otherwise false
        */

        bool isOpen() const;

        /*
        * Toggles the fullscreen state of the window
        * Switches between fullscreen and windowed mode
        */

        void toggleFullscreen();

        /*
        * Checks whether the window is currently in fullscreen mode
        * Returns true if fullscreen is enabled, otherwise false
        */

        bool isFullscreen() const;

        /*
        * Toggles the borderless state of the window
        * Switches between decorated and borderless window mode
        */

        void toggleBorderless();
        /*
        * Minimizes the window
        * Reduces the window to its minimized state
        */
        void minimize();
        /*
        * Checks whether the window is currently minimized
        * Returns true if the window is minimized, otherwise false
        */
        bool isMinimized() const;

        /*
        * Maximizes the window
        * Expands the window to its maximized state
        */

        void maximize();
        
        /*
        * Checks whether the window is currently maximized
        * Returns true if the window is maximized, otherwise false
        */
        
        bool isMaximized() const;

        /*
        * @param file The filesystem path to the icon image
        * Sets the window icon using the specified image file
        */

        void setIcon(std::filesystem::path file);

         /*
        * Returns the filesystem path of the current window icon
        * Returns a constant reference to the stored icon path
        */
        const std::filesystem::path& getIcon() const;

       /*
        * Checks whether the window currently has input focus
        * Returns true if the window is focused, otherwise false
        */

        bool isFocused() const;

        /*
        * Closes the window
        * Requests the window to enter its closed state
        */

        void close();

        /*
        * @param dimensions The new window dimensions
        * Changes the size of the window
        */

        void setSize(const Vec<u32>& dimensions);
        /*
        * Returns the current window dimensions
        * Returns a Vec2u containing the width and height in pixels
        */
        Vec2u getSize() const;

        /*
        * Checks whether the window has been resized
        * Returns true if the window dimensions have changed, otherwise false
        */

        bool isResized() const;

        /*
        * @param title The new window title
        * Changes the title displayed in the window title bar
        */

        void setTitle(std::string title);

        /*
        * Returns the current window title
        * Returns a constant reference to the stored title string
        */

        const std::string& getTitle() const;

         /*
        * @param fps The target framerate in frames per second
        * Sets the target frame rate of the window
        */

        void setTargetFPS(u32 fps);

        /*
        * Returns the target frame rate
        * Returns the configured target frames per second
        */

        u32 getTargetFPS() const;

        /*
        * Returns the current framerate
        * Returns the number of frames rendered per second
        */

        u32 getFPS() const;

        /*
        * @param flags The window flags to apply
        * Replaces the current window flags with the specified flags
        */

        void setFlags(WindowFlag flags);

        /*
        * @param flags The window flags to enable
        * Adds the specified flags to the current window configuration
        */

        void addFlags(WindowFlag flags);

        /*
        * @param flags The window flags to disable
        * Removes the specified flags from the current window configuration
        */

        void removeFlags(WindowFlag flags);

        /*
        * @param flag The window flag to check
        * Checks whether the specified flag is currently enabled
        * Returns true if the flag is enabled, otherwise false
        */

        bool hasFlag(WindowFlag flag) const;

        /*
        * @param position The new window position
        * Changes the position of the window on the screen
        */

        void setPosition(const Vec<i32>& position);

        /*
        * Returns the current window position
        * Returns a Vec2i containing the horizontal and vertical coordinates
        */

        Vec2i getPosition() const;
        
        /*
        * Checks whether the window should be closed
        * Returns true if a close request has been received, otherwise false
        */

        bool shouldClose() const;
        
        private:

        struct Impl;
        std::unique_ptr<Impl> impl;
    };

    /*
    * @param lhs The left-hand window flag
    * @param rhs The right-hand window flag
    * Combines two window flags using the bitwise OR operation
    * Returns a Window::Flag containing the combined flags
    */

    inline WindowFlag operator|(WindowFlag lhs, WindowFlag rhs){

        return static_cast<WindowFlag>(static_cast<u32>(lhs) | static_cast<u32>(rhs));
    }

    /*
    * @param lhs The left-hand window flag
    * @param rhs The right-hand window flag
    * Performs a bitwise AND operation between two window flags
    * Returns a Window::Flag containing only the flags enabled in both operands
    */

    inline WindowFlag operator&(WindowFlag lhs, WindowFlag rhs){

        return static_cast<WindowFlag>(static_cast<u32>(lhs) & static_cast<u32>(rhs));
    }

    /*
    * @param lhs The window flag variable to modify
    * @param rhs The window flags to add
    * Combines the right-hand flags with the left-hand flags using bitwise OR
    * Modifies lhs and returns a reference to it
    */
    
    inline WindowFlag& operator|=(WindowFlag& lhs ,WindowFlag rhs){

        lhs = lhs | rhs;

        return lhs;
    }
}