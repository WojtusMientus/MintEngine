#pragma once

#include "InputContext.h"
#include "InputKeys.h"
#include "InputStructs.h"
#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class InputContext;

    enum class InputLayer : uint8
    {
        Runtime,
        Editor,
        EditorAndRuntime
    };


    class InputManager: public ISubsystem<InputManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(InputManager);

        public:
            InputManager();
            ~InputManager() override;

            void Init() override;
            void PostInit() override;
            void PreUpdate() override;
            void Update() override;
            void Shutdown() override;

            template<typename Object>
            void BindOnKeyEvent(KeyBinding InBinding, InputLayer InInputLayer,
                Object* InBindingObject, void(Object::*InFunctionToBind)());

            template<typename Object>
            void BindOnMouseKeyEvent(MouseBinding InBinding, InputLayer InInputLayer,
                Object* InBindingObject, void(Object::*InFunctionToBind)());

            template<typename Object>
            void BindOnMouseScrollEvent(InputLayer InInputLayer, Object* InBindingObject,
                void(Object::*InFunctionToBind)(Vector2 /* ScrollOffset */));

            template<typename Object>
            void BindOnMousePositionChangedEvent(InputLayer InInputLayer, Object* InBindingObject,
                void(Object::*InFunctionToBind)(Vector2 /* Position */));

            template<typename Object>
            void BindOnMouseMovementEvent(InputLayer InInputLayer, Object* InBindingObject,
                void(Object::*InFunctionToBind)(Vector2 /* MoveOffset */));


        private:

            void BindCallbacks();

            void OnKeyEventInternal(int32 InKey, int32 InScanCode, int32 InAction, int32 InMods);
            void OnMouseButtonEventInternal(int32 InMouseKey, int32 InAction, int32 InMods);
            void OnMouseScrollEventInternal(float64 InOffsetX, float64 InOffsetY);
            void OnMousePositionEventInternal(float64 InPositionX, float64 InPositionY);

            void DispatchEvents();


            TUniquePtr<InputContext> m_EditorInputContext;

            KeyboardInputData m_KeyboardInputData = KeyboardInputData();
            MouseInputData m_MouseInputData = MouseInputData();
    };

    template<typename Object>
    void InputManager::BindOnKeyEvent(KeyBinding InBinding, InputLayer InInputLayer, Object* InBindingObject,
        void(Object::*InFunctionToBind)())
    {
        m_EditorInputContext->AddKeyBinding(InBinding, InBindingObject, InFunctionToBind);
    }

    template<typename Object>
    void InputManager::BindOnMouseKeyEvent(MouseBinding InBinding, InputLayer InInputLayer, Object *InBindingObject,
        void(Object::*InFunctionToBind)())
    {
        m_EditorInputContext->AddMouseKeyBinding(InBinding, InBindingObject, InFunctionToBind);
    }

    template<typename Object>
    void InputManager::BindOnMouseScrollEvent(InputLayer InInputLayer, Object *InBindingObject,
        void(Object::*InFunctionToBind)(Vector2))
    {
        m_EditorInputContext->AddMouseScrollBinding(InBindingObject, InFunctionToBind);
    }

    template<typename Object>
    void InputManager::BindOnMousePositionChangedEvent(InputLayer InInputLayer, Object *InBindingObject,
        void(Object::*InFunctionToBind)(Vector2))
    {
        m_EditorInputContext->AddMousePositionBinding(InBindingObject, InFunctionToBind);
    }

    template<typename Object>
    void InputManager::BindOnMouseMovementEvent(InputLayer InInputLayer, Object *InBindingObject,
        void(Object::*InFunctionToBind)(Vector2))
    {
        m_EditorInputContext->AddMouseMoveBinding(InBindingObject, InFunctionToBind);
    }
}
