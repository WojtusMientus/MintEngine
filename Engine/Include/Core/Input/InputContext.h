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
            void AddKeyBinding(KeyBinding InBinding, Object *InBindingObject,
                void(Object::*InFunctionToBind)());

            template<typename Object>
            void AddMouseKeyBinding(MouseBinding InBinding, Object *InBindingObject,
                void(Object::*InFunctionToBind)());

            template<typename Object>
            void AddMouseScrollBinding(Object* InBindingObject,
                void(Object::*InFunctionToBind)(Vector2 /* ScrollOffset */));

            template<typename Object>
            void AddMouseMoveBinding(Object* InBindingObject,
                void(Object::*InFunctionToBind)(Vector2 /* MoveOffset */));

            template<typename Object>
            void AddMousePositionBinding(Object* InBindingObject,
                void(Object::*InFunctionToBind)(Vector2 /* Position */));


            void ClearBindings();
            void DispatchInput(const KeyboardInputData& InKeyboardInputData, const MouseInputData& InMouseInputData);

        private:

            TArray<TUniquePtr<IInputBinding>> m_InputBindings;
    };

    template<typename Object>
    void InputContext::AddKeyBinding(KeyBinding InBinding, Object* InBindingObject,
        void(Object::*InFunctionToBind)())
    {
        m_InputBindings.EmplaceBack(std::make_unique<KeyboardBinding>(InBinding, InBindingObject, InFunctionToBind));
        CHECK(m_InputBindings.Back().get() != nullptr);
    }

    template<typename Object>
    void InputContext::AddMouseKeyBinding(MouseBinding InBinding, Object *InBindingObject,
        void(Object::*InFunctionToBind)())
    {
        m_InputBindings.EmplaceBack(std::make_unique<MouseButtonBinding>(InBinding, InBindingObject, InFunctionToBind));
        CHECK(m_InputBindings.Back().get() != nullptr);
    }

    template<typename Object>
    void InputContext::AddMouseScrollBinding(Object* InBindingObject, void(Object::*InFunctionToBind)(Vector2))
    {
        m_InputBindings.EmplaceBack(std::make_unique<MouseScrollBinding>(InBindingObject, InFunctionToBind));
        CHECK(m_InputBindings.Back().get() != nullptr);
    }

    template<typename Object>
    void InputContext::AddMouseMoveBinding(Object* InBindingObject, void(Object::*InFunctionToBind)(Vector2))
    {
        m_InputBindings.EmplaceBack(std::make_unique<MouseMoveBinding>(InBindingObject, InFunctionToBind));
        CHECK(m_InputBindings.Back().get() != nullptr);
    }

    template<typename Object>
    void InputContext::AddMousePositionBinding(Object *InBindingObject, void(Object::*InFunctionToBind)(Vector2))
    {
        m_InputBindings.EmplaceBack(std::make_unique<MousePositionBinding>(InBindingObject, InFunctionToBind));
        CHECK(m_InputBindings.Back().get() != nullptr);
    }
}
