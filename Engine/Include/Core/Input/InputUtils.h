#pragma once

#include "InputKeys.h"
#include "Core/Utilities/CoreMacros.h"


namespace Mint::Core
{
    struct InputUtils
    {
        inline static constexpr KeyState FrameKeyTransitions[4] = {
            KeyState::None,         // None         -> None
            KeyState::Triggered,    // Started      -> Triggered
            KeyState::Triggered,    // Triggered    -> Triggered
            KeyState::None          // Released     -> None
        };

        NO_DISCARD FORCEINLINE static KeyState GetNextKeyState(const KeyState& InCurrentKeyState)
        {
            return FrameKeyTransitions[static_cast<uint8>(InCurrentKeyState)];
        }

        inline static constexpr KeyState GLFWToKeyStateMap[3] =
        {
            KeyState::Released,     // GLFW_RELEASE = 0 -> Released
            KeyState::Started,      // GLFW_PRESS = 1   -> Started
            KeyState::Triggered     // GLFW_REPEAT = 2  -> Triggered
        };

        NO_DISCARD FORCEINLINE static constexpr KeyState GLFWActionToKeyState(int32 InGLFWAction)
        {
            return GLFWToKeyStateMap[InGLFWAction];
        }
    };
}
