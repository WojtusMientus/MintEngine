#pragma once

#include "InputStructs.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    class IInputBinding
    {
        public:

            virtual ~IInputBinding() = default;

            virtual bool MatchesInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) = 0;

            virtual void BroadcastInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) = 0;
    };

    class KeyboardBinding: public IInputBinding
    {

        public:
            KeyboardBinding() = delete;

            template<typename Object>
            KeyboardBinding(KeyBinding InKeyBinding, Object* InObject, void(Object::*InFunctionToBind)())
                : m_KeyBinding(InKeyBinding)
            {
                OnKeyInputBinding.BindRaw(InObject, InFunctionToBind);
            }

            bool MatchesInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                return InKeyboardInputData.IsKeyInState(m_KeyBinding.Key, m_KeyBinding.State);
            }

            void BroadcastInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                OnKeyInputBinding.ExecuteIfBound();
            }

        private:

            KeyBinding m_KeyBinding;
            DEFINE_DELEGATE(OnKeyInputBinding);
    };

    class MouseButtonBinding: public IInputBinding
    {

        public:
            MouseButtonBinding() = delete;

            template<typename Object>
            MouseButtonBinding(MouseBinding InKeyBinding, Object* InObject, void(Object::*InFunctionToBind)())
                : m_MouseBinding(InKeyBinding)
            {
                OnMouseInputBinding.BindRaw(InObject, InFunctionToBind);
            }

            bool MatchesInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                return InMouseInputData.IsButtonInState(m_MouseBinding.MouseKey, m_MouseBinding.State);
            }

            void BroadcastInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                OnMouseInputBinding.ExecuteIfBound();
            }

        private:

            MouseBinding m_MouseBinding;
            DEFINE_DELEGATE(OnMouseInputBinding);
    };


    class MouseScrollBinding: public IInputBinding
    {

        public:
            MouseScrollBinding() = delete;

            template<typename Object>
            MouseScrollBinding(Object* InObject, void(Object::*InFunctionToBind)(Vector2 /* MouseScrollOffset */))
            {
                OnMouseScrollInputBinding.BindRaw(InObject, InFunctionToBind);
            }

            bool MatchesInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                return InMouseInputData.HasScrolled();
            }

            void BroadcastInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                OnMouseScrollInputBinding.ExecuteIfBound(InMouseInputData.GetScrollDelta());
            }

        private:

            DEFINE_DELEGATE_ONE_PARAM(OnMouseScrollInputBinding, Vector2 /* MouseScrollOffset */);
    };

    class MouseMoveBinding: public IInputBinding
    {

        public:
            MouseMoveBinding() = delete;

            template<typename Object>
            MouseMoveBinding(Object* InObject, void(Object::*InFunctionToBind)(Vector2 /* MouseMoveOffset */))
            {
                OnMouseMoveInputBinding.BindRaw(InObject, InFunctionToBind);
            }

            bool MatchesInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                return InMouseInputData.HasMoved();
            }

            void BroadcastInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                OnMouseMoveInputBinding.ExecuteIfBound(InMouseInputData.GetMoveDelta());
            }

        private:

            DEFINE_DELEGATE_ONE_PARAM(OnMouseMoveInputBinding, Vector2 /* MouseMoveOffset */);
    };


    class MousePositionBinding: public IInputBinding
    {

        public:
            MousePositionBinding() = delete;

            template<typename Object>
            MousePositionBinding(Object* InObject, void(Object::*InFunctionToBind)(Vector2 /* MousePosition */))
            {
                OnMousePositionInputBinding.BindRaw(InObject, InFunctionToBind);
            }

            bool MatchesInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                return InMouseInputData.HasMoved();
            }

            void BroadcastInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) override
            {
                OnMousePositionInputBinding.ExecuteIfBound(InMouseInputData.GetPosition());
            }

        private:

            DEFINE_DELEGATE_ONE_PARAM(OnMousePositionInputBinding, Vector2 /* MousePosition */);
    };
}

