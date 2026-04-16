
#include "Core/Input/InputManager.h"
#include "Core/Engine/MintEngine.h"
#include "Core/Window.h"
#include "Core/Input/InputContext.h"


namespace Mint::Core
{
    InputManager::InputManager(): ISubsystem<InputManager>()
    {
    }

    InputManager::~InputManager()
    {
    }

    void InputManager::Init()
    {
        m_EditorInputContext = std::make_unique<InputContext>();
        CHECK(m_EditorInputContext.get() != nullptr);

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

    void InputManager::Update()
    {
        DispatchEvents();
    }

    void InputManager::Shutdown()
    {
    }

    void InputManager::BindCallbacks()
    {
        MintEngine::Get().GetWindow().OnKeyEvent.BindRaw(this, &InputManager::OnKeyEventInternal);

        MintEngine::Get().GetWindow().OnMouseButton.BindRaw(this, &InputManager::OnMouseButtonEventInternal);
        MintEngine::Get().GetWindow().OnMouseScrollEvent.BindRaw(this, &InputManager::OnMouseScrollEventInternal);
        MintEngine::Get().GetWindow().OnMousePosition.BindRaw(this, &InputManager::OnMousePositionEventInternal);

        MintEngine::Get().GetWindow().RequestInitialInputPoll();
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

    void InputManager::DispatchEvents()
    {
        m_EditorInputContext->DispatchInput(m_KeyboardInputData, m_MouseInputData);
    }
}
