#pragma once

#include "InputStructs.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    enum class InputLayer : uint8
    {
        Runtime,
        Editor
    };

    struct InputBindingHandle
    {
        public:
            InputBindingHandle() = default;
            ~InputBindingHandle() = default;

            InputBindingHandle(const DelegateHandle& InDelegateHandle, InputLayer InLayer):
                m_DelegateInputHandle(InDelegateHandle), m_InputLayer(InLayer) {}

            InputBindingHandle(const InputBindingHandle& InOtherInputBinding)
            {
                m_DelegateInputHandle = InOtherInputBinding.m_DelegateInputHandle;
                m_InputLayer = InOtherInputBinding.m_InputLayer;
            }

            NO_DISCARD const DelegateHandle& GetDelegateHandle() const { return m_DelegateInputHandle; }
            NO_DISCARD InputLayer GetInputLayer() const { return m_InputLayer; }

            NO_DISCARD bool IsValid() const { return m_DelegateInputHandle.IsValid(); }

        private:

            DelegateHandle m_DelegateInputHandle;
            InputLayer m_InputLayer = InputLayer::Runtime;
    };

    class IInputBinding
    {
        public:

            virtual ~IInputBinding() = default;

            virtual bool MatchesInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) = 0;

            virtual void BroadcastInput(const KeyboardInputData& InKeyboardInputData,
                const MouseInputData& InMouseInputData) = 0;

            virtual void RemoveBinding(const DelegateHandle& InDelegateHandleToRemove) = 0;
    };

    class KeyboardBinding: public IInputBinding
    {

        public:
            KeyboardBinding() = default;

            template<typename Object>
            DelegateHandle AddBinding(KeyBinding InKeyBinding, Object* InObject, void(Object::*InFunctionToBind)())
            {
                m_KeyBinding = InKeyBinding;
                return OnKeyInputBinding.BindRaw(InObject, InFunctionToBind);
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

            void RemoveBinding(const DelegateHandle& InDelegateHandleToRemove) override
            {
                OnKeyInputBinding.Remove(InDelegateHandleToRemove);
            }

        private:

            KeyBinding m_KeyBinding;
            DEFINE_DELEGATE(OnKeyInputBinding);
    };

    class MouseButtonBinding: public IInputBinding
    {

        public:
            MouseButtonBinding() = default;

            template<typename Object>
            DelegateHandle AddBinding(MouseBinding InKeyBinding, Object* InObject, void(Object::*InFunctionToBind)())
            {
                m_MouseBinding = InKeyBinding;
                return OnMouseInputBinding.BindRaw(InObject, InFunctionToBind);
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

            void RemoveBinding(const DelegateHandle& InDelegateHandleToRemove) override
            {
                OnMouseInputBinding.Remove(InDelegateHandleToRemove);
            }

        private:

            MouseBinding m_MouseBinding;
            DEFINE_DELEGATE(OnMouseInputBinding);
    };


    class MouseScrollBinding: public IInputBinding
    {

        public:
            MouseScrollBinding() = default;

            template<typename Object>
            DelegateHandle AddBinding(Object* InObject, void(Object::*InFunctionToBind)(const Vector2& /* MouseScrollOffset */))
            {
                return OnMouseScrollInputBinding.BindRaw(InObject, InFunctionToBind);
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

            void RemoveBinding(const DelegateHandle& InDelegateHandleToRemove) override
            {
                OnMouseScrollInputBinding.Remove(InDelegateHandleToRemove);
            }

        private:

            DEFINE_DELEGATE_ONE_PARAM(OnMouseScrollInputBinding, const Vector2& /* MouseScrollOffset */);
    };

    class MouseMoveBinding: public IInputBinding
    {

        public:
            MouseMoveBinding() = default;

            template<typename Object>
            DelegateHandle AddBinding(Object* InObject, void(Object::*InFunctionToBind)(const Vector2& /* MouseMoveOffset */))
            {
                return OnMouseMoveInputBinding.BindRaw(InObject, InFunctionToBind);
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

            void RemoveBinding(const DelegateHandle& InDelegateHandleToRemove) override
            {
                OnMouseMoveInputBinding.Remove(InDelegateHandleToRemove);
            }


        private:

            DEFINE_DELEGATE_ONE_PARAM(OnMouseMoveInputBinding, const Vector2& /* MouseMoveOffset */);
    };


    class MousePositionBinding: public IInputBinding
    {

        public:
            MousePositionBinding() = default;

            template<typename Object>
            DelegateHandle AddBinding(Object* InObject, void(Object::*InFunctionToBind)(const Vector2& /* MousePosition */))
            {
                return OnMousePositionInputBinding.BindRaw(InObject, InFunctionToBind);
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

            void RemoveBinding(const DelegateHandle& InDelegateHandleToRemove) override
            {
                OnMousePositionInputBinding.Remove(InDelegateHandleToRemove);
            }

        private:

            DEFINE_DELEGATE_ONE_PARAM(OnMousePositionInputBinding, const Vector2& /* MousePosition */);
    };
}

