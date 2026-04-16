#pragma once

#include "InputKeys.h"
#include "InputUtils.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct KeyData
    {
        KeyState PreviousFrameState = KeyState::None;
        KeyState CurrentFrameState = KeyState::None;
    };

    struct KeyBinding
    {
        InputKey Key;
        KeyState State = KeyState::None;
    };

    struct MouseBinding
    {
        MouseInputKey MouseKey;
        KeyState State = KeyState::None;
    };

    struct MousePositionData
    {
        Vector2 CurrentPosition = Vector2(0.0f, 0.0f);
        Vector2 PreviousPosition = Vector2(0.0f, 0.0f);
    };

    struct OffsetData
    {
        Vector2 OffsetVector = Vector2(0.0f, 0.0f);

        void Reset()
        {
            OffsetVector = Vector2(0.0f, 0.0f);
        }
    };

    struct KeyboardInputData
    {
        public:
            TArray<KeyData> KeyboardKeys;

            KeyboardInputData()
            {
                KeyboardKeys.AddZeroed(s_KeyboardKeysCount);
            }

            void UpdateInputBasedOnPreviousFrame()
            {
                UpdatePreviousKeyState();
            }

            void UpdateCurrentKeyState(int32 InKey, int32 InGLFWAction)
            {
                KeyboardKeys[InKey].CurrentFrameState = InputUtils::GLFWActionToKeyState(InGLFWAction);
            }

            void UpdatePreviousKeyState()
            {
                for (KeyData& CurrentKeyData : KeyboardKeys)
                {
                    CurrentKeyData.PreviousFrameState = CurrentKeyData.CurrentFrameState;
                    CurrentKeyData.CurrentFrameState = InputUtils::GetNextKeyState(CurrentKeyData.CurrentFrameState);
                }
            }

            NO_DISCARD FORCEINLINE bool IsKeyInState(InputKey InKey, KeyState InState) const
            {
                return KeyboardKeys[static_cast<uint16>(InKey)].CurrentFrameState == InState;
            }

        private:

            inline static constexpr const int32 s_KeyboardKeysCount = KEY_LAST + 1;
    };

    struct MouseInputData
    {
        public:

            TArray<KeyData> MouseButtons;

            MousePositionData MousePosition;

            OffsetData MouseMoveDelta;
            OffsetData MouseScrollDelta;

            MouseInputData()
            {
                MouseButtons.AddZeroed(s_MouseButtonsCount);
            }

            void UpdateInputBasedOnPreviousFrame()
            {
                UpdatePreviousKeyState();
                UpdatePreviousPositionData();
                UpdateOffsetData();
            }

            void UpdatePreviousKeyState()
            {
                for (KeyData& CurrentKeyData : MouseButtons)
                {
                    CurrentKeyData.PreviousFrameState = CurrentKeyData.CurrentFrameState;
                    CurrentKeyData.CurrentFrameState = InputUtils::GetNextKeyState(CurrentKeyData.CurrentFrameState);
                }
            }
            void UpdatePreviousPositionData()
            {
                MousePosition.PreviousPosition = MousePosition.CurrentPosition;
            }

            void UpdateOffsetData()
            {
                MouseMoveDelta.Reset();
                MouseScrollDelta.Reset();
            }


            void UpdateCurrentKeyState(int32 InKey, int32 InGLFWAction)
            {
                MouseButtons[InKey].CurrentFrameState = InputUtils::GLFWActionToKeyState(InGLFWAction);
            }

            void UpdateCurrentMousePosition(float64 InPositionX, float64 InPositionY)
            {
                MousePosition.CurrentPosition = Vector2(InPositionX, InPositionY);
                MouseMoveDelta.OffsetVector = MousePosition.CurrentPosition - MousePosition.PreviousPosition;
            }

            void UpdateCurrentScrollOffset(float64 InOffsetX, float64 InOffsetY)
            {
                MouseScrollDelta.OffsetVector = Vector2(InOffsetX, InOffsetY);
            }

            NO_DISCARD FORCEINLINE bool IsButtonInState(MouseInputKey InKey, KeyState InState) const
            {
                return MouseButtons[static_cast<uint16>(InKey)].CurrentFrameState == InState;
            }

            NO_DISCARD FORCEINLINE bool HasScrolled() const
            {
                return MouseScrollDelta.OffsetVector != Vector2(0.0f, 0.0f);
            }

            NO_DISCARD FORCEINLINE bool HasMoved() const
            {
                return MouseMoveDelta.OffsetVector != Vector2(0.0f, 0.0f);
            }

            NO_DISCARD FORCEINLINE Vector2 GetPosition() const
            {
                return MousePosition.CurrentPosition;
            }

            NO_DISCARD FORCEINLINE Vector2 GetMoveDelta() const
            {
                return MouseMoveDelta.OffsetVector;
            }

            NO_DISCARD FORCEINLINE Vector2 GetScrollDelta() const
            {
                return MouseScrollDelta.OffsetVector;
            }

        private:

            inline static constexpr const int32 s_MouseButtonsCount = MOUSE_BUTTON_LAST + 1;
    };
}