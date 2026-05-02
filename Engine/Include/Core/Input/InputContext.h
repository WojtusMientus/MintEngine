#pragma once

#include "InputBinding.h"
#include "InputStructs.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class IInputBinding;

    class InputContext
    {
        DEFINE_LOG_CATEGORY(InputContext);

        public:
            InputContext() = default;
            ~InputContext() = default;

            template<typename Object>
            DelegateHandle AddKeyBinding(KeyBinding InBinding, Object *InBindingObject,
                void(Object::*InFunctionToBind)());

            template<typename Object>
            DelegateHandle AddMouseKeyBinding(MouseBinding InBinding, Object *InBindingObject,
                void(Object::*InFunctionToBind)());

            template<typename Object>
            DelegateHandle AddMouseScrollBinding(Object* InBindingObject,
                void(Object::*InFunctionToBind)(const Vector2& /* ScrollOffset */));

            template<typename Object>
            DelegateHandle AddMouseMoveBinding(Object* InBindingObject,
                void(Object::*InFunctionToBind)(const Vector2& /* MoveOffset */));

            template<typename Object>
            DelegateHandle AddMousePositionBinding(Object* InBindingObject,
                void(Object::*InFunctionToBind)(const Vector2& /* Position */));


            void RemoveBinding(const DelegateHandle& InDelegateHandleToRemove);
            void ClearBindings();
            void DispatchInput(const KeyboardInputData& InKeyboardInputData, const MouseInputData& InMouseInputData);

        private:

            TArray<TUniquePtr<IInputBinding>> m_InputBindings;
    };

    template<typename Object>
    DelegateHandle InputContext::AddKeyBinding(KeyBinding InBinding, Object* InBindingObject,
        void(Object::*InFunctionToBind)())
    {
        TUniquePtr<KeyboardBinding> NewKeyboardBinding = std::make_unique<KeyboardBinding>();
        DelegateHandle CreatedBindingHandle = NewKeyboardBinding->AddBinding(InBinding, InBindingObject, InFunctionToBind);
        m_InputBindings.Add(std::move(NewKeyboardBinding));

        return CreatedBindingHandle;
    }

    template<typename Object>
    DelegateHandle InputContext::AddMouseKeyBinding(MouseBinding InBinding, Object *InBindingObject,
        void(Object::*InFunctionToBind)())
    {
        TUniquePtr<MouseButtonBinding> NewKeyboardBinding = std::make_unique<MouseButtonBinding>();
        DelegateHandle CreatedBindingHandle = NewKeyboardBinding->AddBinding(InBinding, InBindingObject, InFunctionToBind);
        m_InputBindings.Add(std::move(NewKeyboardBinding));

        return CreatedBindingHandle;
    }

    template<typename Object>
    DelegateHandle InputContext::AddMouseScrollBinding(Object* InBindingObject, void(Object::*InFunctionToBind)(const Vector2&))
    {
        TUniquePtr<MouseScrollBinding> NewKeyboardBinding = std::make_unique<MouseScrollBinding>();
        DelegateHandle CreatedBindingHandle = NewKeyboardBinding->AddBinding(InBindingObject, InFunctionToBind);
        m_InputBindings.Add(std::move(NewKeyboardBinding));

        return CreatedBindingHandle;
    }

    template<typename Object>
    DelegateHandle InputContext::AddMouseMoveBinding(Object* InBindingObject, void(Object::*InFunctionToBind)(const Vector2&))
    {
        TUniquePtr<MouseMoveBinding> NewKeyboardBinding = std::make_unique<MouseMoveBinding>();
        DelegateHandle CreatedBindingHandle = NewKeyboardBinding->AddBinding(InBindingObject, InFunctionToBind);
        m_InputBindings.Add(std::move(NewKeyboardBinding));

        return CreatedBindingHandle;
    }

    template<typename Object>
    DelegateHandle InputContext::AddMousePositionBinding(Object *InBindingObject, void(Object::*InFunctionToBind)(const Vector2&))
    {
        TUniquePtr<MousePositionBinding> NewKeyboardBinding = std::make_unique<MousePositionBinding>();
        DelegateHandle CreatedBindingHandle = NewKeyboardBinding->AddBinding(InBindingObject, InFunctionToBind);
        m_InputBindings.Add(std::move(NewKeyboardBinding));

        return CreatedBindingHandle;
    }
}
