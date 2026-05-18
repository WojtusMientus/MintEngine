
#include "Core/Input/InputManager.h"
#include "Core/Engine/MintEngine.h"
#include "Core/Window.h"
#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Game/Utility/GameDelegates.h"
#include "Core/Input/InputContext.h"


namespace Mint::Core
{
    void InputManager::Init()
    {
        m_ViewportInputContext = std::make_unique<InputContext>();
        m_RuntimeInputContext = std::make_unique<InputContext>();
        m_CurrentInputContext = m_ViewportInputContext.get();

        MT_LOG_INFO("Init");
    }

    void InputManager::PostInit()
    {
        BindCallbacks();
        MT_LOG_INFO("Post Init");
    }

    void InputManager::PreUpdate()
    {
        m_KeyboardInputData.UpdateInputBasedOnPreviousFrame();
        m_MouseInputData.UpdateInputBasedOnPreviousFrame();
    }

    void InputManager::Update(float32 InDeltaTime)
    {
        DispatchEvents();
    }

    void InputManager::Shutdown()
    {
    }

    void InputManager::RemoveBinding(const InputBindingHandle& InInputHandle)
    {
        InputContext& CorrectInputContext = GetInputContext(InInputHandle.GetInputLayer());
        CorrectInputContext.RemoveBinding(InInputHandle.GetDelegateHandle());
    }

    void InputManager::SetEditorContextEnabled(bool InEnable)
    {
        if (m_CurrentInputContext == m_RuntimeInputContext.get())
        {
            return;
        }

        if (m_CurrentInputContext == nullptr && InEnable)
        {
            m_CurrentInputContext = m_ViewportInputContext.get();
        }

        else if (m_CurrentInputContext == m_ViewportInputContext.get() && !InEnable)
        {
            m_CurrentInputContext = nullptr;
        }
    }

    void InputManager::BindCallbacks()
    {
        MintEngine::Get().GetWindow().OnKeyEvent.BindRaw(this, &InputManager::OnKeyEventInternal);

        MintEngine::Get().GetWindow().OnMouseButton.BindRaw(this, &InputManager::OnMouseButtonEventInternal);
        MintEngine::Get().GetWindow().OnMouseScrollEvent.BindRaw(this, &InputManager::OnMouseScrollEventInternal);
        MintEngine::Get().GetWindow().OnMousePosition.BindRaw(this, &InputManager::OnMousePositionEventInternal);

        MintEngine::Get().GetWindow().RequestInitialInputPoll();

        GameDelegates::OnWorldPreInitPlay.BindRaw(this, &InputManager::HandleOnWorldPreInitPlay);
        GameDelegates::OnWorldPostEndPlay.BindRaw(this, &InputManager::HandleOnWorldPostEndPlay);
    }

    InputContext& InputManager::GetInputContext(InputLayer InInputLayer)
    {
        switch (InInputLayer)
        {
            case InputLayer::Runtime: return *m_RuntimeInputContext;
            case InputLayer::Editor:  return *m_ViewportInputContext;
        }

        return *m_RuntimeInputContext;
    }

    void InputManager::OnKeyEventInternal(int32 InKey, int32 InScanCode, int32 InAction, int32 InMods)
    {
        m_KeyboardInputData.UpdateCurrentKeyState(InKey, InAction);
    }

    void InputManager::OnMouseButtonEventInternal(int32 InMouseKey, int32 InAction, int32 InMods)
    {
        m_MouseInputData.UpdateCurrentKeyState(InMouseKey, InAction);
    }

    void InputManager::OnMouseScrollEventInternal(float64 InOffsetX, float64 InOffsetY)
    {
        m_MouseInputData.UpdateCurrentScrollOffset(InOffsetX, InOffsetY);
    }

    void InputManager::OnMousePositionEventInternal(float64 InPositionX, float64 InPositionY)
    {
        m_MouseInputData.UpdateCurrentMousePosition(InPositionX, InPositionY);
    }

    void InputManager::HandleOnWorldPreInitPlay()
    {
        ClearRuntimeContext();
        m_CurrentInputContext = m_RuntimeInputContext.get();
    }

    void InputManager::HandleOnWorldPostEndPlay()
    {
        m_CurrentInputContext = m_ViewportInputContext.get();
    }

    void InputManager::DispatchEvents()
    {
        if (IsValidRaw(m_CurrentInputContext))
        {
            m_CurrentInputContext->DispatchInput(m_KeyboardInputData, m_MouseInputData);
        }
    }

    void InputManager::ClearRuntimeContext()
    {
        m_RuntimeInputContext->ClearBindings();
    }
}
