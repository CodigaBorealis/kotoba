#include "Kotoba/Systems/Window/Window.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Raylib.hpp"
#include "Kotoba/Core/Resources.hpp"
#include "Kotoba/Core/Exception.hpp"
#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Core/Config.hpp"
#include <raylib.h>

namespace Kotoba{

    struct Window::Impl{

        std::filesystem::path icon{};
        std::string title{};
        bool requestedClose{false};
        u32 targetFPS{};
        WindowFlag flags{WindowFlag::None};
        //Reasonable since raylib does use int
        /**
        - Converts Window::Flag bitmasks into Raylib config flag bitmasks.
        - @param flags Engine window flags to translate.
        - @return Combined Raylib config flag mask.
        */
        static unsigned int toRaylibFlags(WindowFlag flags){

            unsigned int result = 0;

            const auto has = [flags](WindowFlag flag) {

                return (static_cast<u32>(flags) & static_cast<u32>(flag)) != 0;
            };

            if(has(WindowFlag::Fullscreen)) result |= FLAG_FULLSCREEN_MODE;

            if(has(WindowFlag::Resizable)) result |= FLAG_WINDOW_RESIZABLE;

            if(has(WindowFlag::Undecorated)) result |= FLAG_WINDOW_UNDECORATED;

            if(has(WindowFlag::Hidden)) result |= FLAG_WINDOW_HIDDEN;

            if(has(WindowFlag::Minimized)) result |= FLAG_WINDOW_MINIMIZED;

            if(has(WindowFlag::Maximized)) result |= FLAG_WINDOW_MAXIMIZED;

            if(has(WindowFlag::Unfocused)) result |= FLAG_WINDOW_UNFOCUSED;

            if(has(WindowFlag::Topmost)) result |= FLAG_WINDOW_TOPMOST;

            if(has(WindowFlag::AlwaysRun)) result |= FLAG_WINDOW_ALWAYS_RUN;

            if(has(WindowFlag::Transparent)) result |= FLAG_WINDOW_TRANSPARENT;

            if(has(WindowFlag::HighDPI)) result |= FLAG_WINDOW_HIGHDPI;

            if(has(WindowFlag::VSync)) result |= FLAG_VSYNC_HINT;

            if(has(WindowFlag::MSAA4X)) result |= FLAG_MSAA_4X_HINT;

            if(has(WindowFlag::Interlaced)) result |= FLAG_INTERLACED_HINT;

            return result;
        }
    };
    /**
    - Initializes the application window and Raylib context using the given
    - configuration.
    - @param config Window setup options including dimensions, title, FPS,
    - flags, and icon path.
    - @throws WindowException If a window is already initialized.
    */
    Window::Window(const WindowConfig& config)
        :
        impl(std::make_unique<Impl>())
        {

        if(::IsWindowReady()) throw WindowException("Cannot create more than one window instance", ErrorCode::WindowAlreadyExists);

        setFlags(config.flags);

        ::InitWindow(config.dimensions.x, config.dimensions.y, nullptr);

        setTargetFPS(config.targetFPS);

        setTitle(config.title);

        setIcon(config.icon);

        ::SetExitKey(KEY_NULL);
    }
        
    Window::~Window(){

        if(::IsWindowReady()) ::CloseWindow();
        
    }
    /**
    - Checks whether the window is initialized, not closing, and not
    - requested to close.
    - @return True if the window is open and active, false otherwise.
    - @throws WindowException If the window has not been initialized.
    */
    bool Window::isOpen() const{

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return ::IsWindowReady() && !::WindowShouldClose() && !impl->requestedClose;
    }

    /**
    - Toggles fullscreen mode for the window.
    - @throws WindowException If the window has not been initialized.
    */
    void Window::toggleFullscreen(){

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        ::ToggleFullscreen();
    }
    /**
    - Checks whether the window is currently in fullscreen mode.
    - @return True if fullscreen is active, false otherwise.
    - @throws WindowException If the window has not been initialized.
    */
    bool Window::isFullscreen() const{

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return ::IsWindowFullscreen();
    }

    /**
    - Toggles borderless windowed mode for the window.
    - @throws WindowException If the window has not been initialized.
    */
    void Window::toggleBorderless(){

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        ::ToggleBorderlessWindowed();
    }
    
    /**
    - Minimizes the window.
    - @throws WindowException If the window has not been initialized.
    */
    void Window::minimize(){

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        ::MinimizeWindow();
    }
    /**
    - Checks whether the window is currently minimized.
    - @return True if minimized, false otherwise.
    - @throws WindowException If the window has not been initialized.
    */
    bool Window::isMinimized() const{

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return ::IsWindowMinimized();
    }

    /**
    - Maximizes the window.
    - @throws WindowException If the window has not been initialized.
    */
    void Window::maximize(){

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        ::MaximizeWindow();
    }
    /**
    - Checks whether the window is currently maximized.
    - @return True if maximized, false otherwise.
    - @throws WindowException If the window has not been initialized.
    */
    bool Window::isMaximized() const{

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return ::IsWindowMaximized();
    }

    /**
    - Loads an image file and sets it as the window icon if non-empty.
    - @param file Path to the icon image file.
    - @throws WindowException If the window has not been initialized.
    */
    void Window::setIcon(std::filesystem::path file){

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        if(file.empty()) return;

        Image icon{file};

        ::SetWindowIcon(icon.native());
    }
    /**
    - Returns the stored icon path.
    - @return Const reference to the icon path.
    - @throws WindowException If the window has not been initialized.
    */
    const std::filesystem::path& Window::getIcon() const{

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        
        return impl->icon;
    }

    /**
    - Checks whether the window currently has input focus.
    - @return True if focused, false otherwise.
    - @throws WindowException If the window has not been initialized.
    */
    bool Window::isFocused() const{
        
        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return ::IsWindowFocused();
    }

    /**
    - Marks the window as requested to close.
    - @throws WindowException If the window has not been initialized.
    */
    void Window::close(){

        if(!::IsWindowReady()) throw WindowException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        impl->requestedClose = true;
    }

    /**
    - Resizes the window to the specified dimensions.
    - @param dimensions Target width and height in pixels.
    - @throws InitializationException If the window has not been initialized.
    */
    void Window::setSize(const Vec<u32>& dimensions){
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        ::SetWindowSize(static_cast<i32>(dimensions.x), static_cast<i32>(dimensions.y));
    }
    /**
    - Returns the current window dimensions.
    - @return Window size as a Vec2u.
    - @throws InitializationException If the window has not been initialized.
    */
    Vec2u Window::getSize() const{
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return {static_cast<u32>(::GetScreenWidth()), static_cast<u32>(GetScreenHeight())};
    }
    /**
    - Checks whether the window was resized on the current frame.
    - @return True if resized, false otherwise.
    - @throws InitializationException If the window has not been initialized.
    */
    bool Window::isResized() const{
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return ::IsWindowResized();
    }
    /**
    - Sets and caches the window title.
    - @param title New window title string.
    - @throws InitializationException If the window has not been initialized.
    */
    void Window::setTitle(std::string title){
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        impl->title = std::move(title);

        ::SetWindowTitle(impl->title.c_str());
    }
    /**
    - Returns the cached window title.
    - @return Const reference to the window title.
    - @throws InitializationException If the window has not been initialized.
    */
    const std::string& Window::getTitle() const{
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return impl->title;
    }

    /**
    - Sets and caches the target frames per second for the window.
    - @param fps Target frame rate.
    - @throws InitializationException If the window has not been initialized.
    */
    void Window::setTargetFPS(u32 fps){
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        impl->targetFPS = fps;

        ::SetTargetFPS(static_cast<i32>(impl->targetFPS));
    }
    /**
    - Returns the configured target frames per second.
    - @return Target FPS value.
    - @throws InitializationException If the window has not been initialized.
    */
    u32 Window::getTargetFPS() const{
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return impl->targetFPS;
    }
    /**
    - Returns the current measured frames per second.
    - @return Current FPS value.
    - @throws InitializationException If the window has not been initialized.
    */
    u32 Window::getFPS() const{
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return static_cast<u32>(::GetFPS());
    }
    /**
    - Replaces the window flags and applies them to Raylib.
    - @param flags New Window::Flag mask.
    */
    void Window::setFlags(WindowFlag flags){
        
        impl->flags = flags;

        ::SetConfigFlags(impl->toRaylibFlags(impl->flags));
    }
    /**
    - Adds one or more flags to the current window flag mask.
    - @param flags Flags to enable.
    */
    void Window::addFlags(WindowFlag flags){

        impl->flags = static_cast<WindowFlag>(static_cast<u32>(impl->flags) | static_cast<u32>(flags));

        if(!::IsWindowReady()) ::SetConfigFlags(impl->toRaylibFlags(impl->flags));;
    }
    /**
    - Removes one or more flags from the current window flag mask.
    - @param flags Flags to disable.
    */
    void Window::removeFlags(WindowFlag flags){

        impl->flags = static_cast<WindowFlag>(static_cast<u32>(impl->flags) & ~static_cast<u32>(flags));

        if(!::IsWindowReady()) ::SetConfigFlags(impl->toRaylibFlags(impl->flags));;
    }
    /**
    - Checks whether all bits in the specified flag mask are set.
    - @param flag Flag or combination of flags to test.
    - @return True if all requested flags are set and non-zero, false otherwise.
    */
    bool Window::hasFlag(WindowFlag flag) const{

        const u32 current = static_cast<u32>(impl->flags);
        const u32 requested = static_cast<u32>(flag);

        return requested != 0 && (current & requested) == requested;
    }
    /**
    - Sets the window position on screen.
    - @param position New window top-left coordinates in pixels.
    - @throws InitializationException If the window has not been initialized.
    */
    void Window::setPosition(const Vec<i32>& position){

        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        ::SetWindowPosition(static_cast<i32>(position.x), static_cast<i32>(position.y));
    }
    /**
    - Returns the current window position on screen.
    - @return Window position as a Vec2i.
    - @throws InitializationException If the window has not been initialized.
    */
    Vec2i Window::getPosition() const{

        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);

        return {::GetWindowPosition()};
    }
    /**
    - Checks whether the window should close due to a close request or
    - Raylib window close signal.
    - @return True if closing has been triggered, false otherwise.
    - @throws InitializationException If the window has not been initialized.
    */
    bool Window::shouldClose() const{
        
        if(!IsWindowReady()) throw InitializationException("Window has not been initialized", ErrorCode::WindowNotInitialized);
 
        return impl->requestedClose || ::WindowShouldClose();
    }
}