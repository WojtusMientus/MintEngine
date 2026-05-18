#pragma once

#include "InputContext.h"
#include "InputKeys.h"
#include "InputStructs.h"
#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class InputContext;

    class InputManager: public ISubsystem<InputManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(InputManager);

        public:
            InputManager() = default;
            ~InputManager() override = default;

            void Init() override;
            void PostInit() override;
            void PreUpdate() override;
            void Update(float32 InDeltaTime) override;
            void Shutdown() override;

            template<typename Object>
            InputBindingHandle BindOnKeyEvent(KeyBinding InBinding, InputLayer InInputLayer,
                Object* InBindingObject, void(Object::*InFunctionToBind)());

            template<typename Object>
            InputBindingHandle BindOnMouseKeyEvent(MouseBinding InBinding, InputLayer InInputLayer,
                Object* InBindingObject, void(Object::*InFunctionToBind)());

            template<typename Object>
            InputBindingHandle BindOnMouseScrollEvent(InputLayer InInputLayer, Object* InBindingObject,
                void(Object::*InFunctionToBind)(const Vector2& /* ScrollOffset */));

            template<typename Object>
            InputBindingHandle BindOnMousePositionChangedEvent(InputLayer InInputLayer, Object* InBindingObject,
                void(Object::*InFunctionToBind)(const Vector2& /* Position */));

            template<typename Object>
            InputBindingHandle BindOnMouseMovementEvent(InputLayer InInputLayer, Object* InBindingObject,
                void(Object::*InFunctionToBind)(const Vector2& /* MoveOffset */));

            void RemoveBinding(const InputBindingHandle& InInputHandle);

            void SetEditorContextEnabled(bool InEnable);

        private:

            void BindCallbacks();

            InputContext& GetInputContext(InputLayer InInputLayer);

            void OnKeyEventInternal(int32 InKey, int32 InScanCode, int32 InAction, int32 InMods);
            void OnMouseButtonEventInternal(int32 InMouseKey, int32 InAction, int32 InMods);
            void OnMouseScrollEventInternal(float64 InOffsetX, float64 InOffsetY);
            void OnMousePositionEventInternal(float64 InPositionX, float64 InPositionY);


            void HandleOnWorldPreInitPlay();
            void HandleOnWorldPostEndPlay();

            void DispatchEvents();

            void ClearRuntimeContext();

            InputContext* m_CurrentInputContext;
            TUniquePtr<InputContext> m_ViewportInputContext;
            TUniquePtr<InputContext> m_RuntimeInputContext;

            KeyboardInputData m_KeyboardInputData = KeyboardInputData();
            MouseInputData m_MouseInputData = MouseInputData();
    };

    template<typename Object>
    InputBindingHandle InputManager::BindOnKeyEvent(KeyBinding InBinding, InputLayer InInputLayer, Object* InBindingObject,
        void(Object::*InFunctionToBind)())
    {
        InputContext& CorrectInputContext = GetInputContext(InInputLayer);
        DelegateHandle InputDelegateHandle = CorrectInputContext.AddKeyBinding(InBinding, InBindingObject, InFunctionToBind);
        return InputBindingHandle(InputDelegateHandle, InInputLayer);
    }

    template<typename Object>
    InputBindingHandle InputManager::BindOnMouseKeyEvent(MouseBinding InBinding, InputLayer InInputLayer, Object *InBindingObject,
        void(Object::*InFunctionToBind)())
    {
        InputContext& CorrectInputContext = GetInputContext(InInputLayer);
        DelegateHandle InputDelegateHandle = CorrectInputContext.AddMouseKeyBinding(InBinding, InBindingObject, InFunctionToBind);
        return InputBindingHandle(InputDelegateHandle, InInputLayer);
    }

    template<typename Object>
    InputBindingHandle InputManager::BindOnMouseScrollEvent(InputLayer InInputLayer, Object *InBindingObject,
        void(Object::*InFunctionToBind)(const Vector2&))
    {
        InputContext& CorrectInputContext = GetInputContext(InInputLayer);
        DelegateHandle InputDelegateHandle = CorrectInputContext.AddMouseScrollBinding(InBindingObject, InFunctionToBind);
        return InputBindingHandle(InputDelegateHandle, InInputLayer);
    }

    template<typename Object>
    InputBindingHandle InputManager::BindOnMousePositionChangedEvent(InputLayer InInputLayer, Object *InBindingObject,
        void(Object::*InFunctionToBind)(const Vector2&))
    {
        InputContext& CorrectInputContext = GetInputContext(InInputLayer);
        DelegateHandle InputDelegateHandle = CorrectInputContext.AddMousePositionBinding(InBindingObject, InFunctionToBind);
        return InputBindingHandle(InputDelegateHandle, InInputLayer);
    }

    template<typename Object>
    InputBindingHandle InputManager::BindOnMouseMovementEvent(InputLayer InInputLayer, Object *InBindingObject,
        void(Object::*InFunctionToBind)(const Vector2&))
    {
        InputContext& CorrectInputContext = GetInputContext(InInputLayer);
        DelegateHandle InputDelegateHandle = CorrectInputContext.AddMouseMoveBinding(InBindingObject, InFunctionToBind);
        return InputBindingHandle(InputDelegateHandle, InInputLayer);
    }
}
