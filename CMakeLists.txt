cmake_minimum_required(VERSION 4.2.3)

project(Kotoba LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    #add_compile_options(-fsanitize=address)

    #add_link_options(-fsanitize=address)

find_package(raylib 5.0 REQUIRED)
find_package(nlohmann_json 3.11 REQUIRED)

add_executable(Kotoba
    src/Window.cpp
    src/Resources.cpp
    src/StringUtils.cpp
    src/Input.cpp
    src/Types.cpp
    src/WindowRenderer.cpp
    src/Rect.cpp
    src/Vec.cpp
    src/RenderExtractor.cpp
    src/AudioExtractor.cpp
    src/AudioPlayer.cpp
    src/ResourceLoader.cpp
    src/Engine.cpp
    src/Clock.cpp
    src/EventDispatcher.cpp
    src/NativeFilesystem.cpp
    src/PresentationSubsystem.cpp
    src/AudioSubsystem.cpp
    src/InputSubsystem.cpp
    src/TimeSubsystem.cpp
    src/SceneSubsystem.cpp
    src/SceneManager.cpp
    src/DiffChecker.cpp
    src/SystemInfoLinux.cpp
    src/TimeInfo.cpp
    src/EnvInfoLinux.cpp
    src/GlobalVariablesCodec.cpp
    src/SaveSlotManager.cpp
    src/SaveSlotEncoder.cpp
    src/PersistencySubsystem.cpp
    src/InputEventCollector.cpp
    src/PointerHItTester.cpp
    src/InputEventProcessor.cpp
    src/Camera.cpp
    src/EntityDeserializer.cpp
    src/EntitySerializer.cpp
    src/SceneSerializer.cpp
    main.cpp
)

target_link_libraries(Kotoba
    PRIVATE
        raylib
        nlohmann_json::nlohmann_json
)

target_include_directories(Kotoba
    PRIVATE
        ${CMAKE_SOURCE_DIR}
)