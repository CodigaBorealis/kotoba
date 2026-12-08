#pragma once
#include "Types.hpp"
#include <limits>

namespace Kotoba{
    /*
    *Represents error codes used throughout the Kotoba engine
    *Groups errors by category using distinct numerical ranges
    */
    enum class ErrorCode : u32{

        None = 0,
        // Window errors
        WindowAlreadyExists = 1000,
        WindowInitializationFailed,
        WindowNotInitialized,
        WindowInvalidState,
        // Resource errors
        ResourceNotFound = 2000,
        ResourceLoadFailed,
        ResourceInvalidFormat,
        ResourceBadRequest,
        ResourceDuplicatedResource,
        // Initialization errors
        GraphicsInitializationFailed = 3000,
        AudioInitializationFailed,
        //Scene errors
        SceneEntityCreationFailed = 4000,
        SceneInvalidEntity,
        SceneComponentAlreadyExists,
        SceneComponentCreationFailed,
        SceneCreationFailed,
        //Value errors
        InvalidArgument = 5000,
        //Memory errors
        BufferCorruption = 6000,
        //Serialization errors
        UnexpectedValue = 7000,
        MissingValue,
        //IO errors
        FilesystemError,
        FileNotFound,
        FileInvalidFormat,
        //nullptr
        NullPointerException = std::numeric_limits<u32>::max()
        

    };
}