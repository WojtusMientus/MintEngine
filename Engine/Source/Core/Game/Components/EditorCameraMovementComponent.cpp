
#include "Core/Game/Components/EditorCameraMovementComponent.h"
#include "Core/Window.h"
#include "Core/Engine/MintEngine.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Input/InputManager.h"


namespace Mint::Core
{
    void EditorCameraMovementComponent::Init(GameObject* InGameObject)
    {
        IComponent::Init(InGameObject);

        m_BoundInputBindings.Reserve(m_InputBindingCount);
        BindCallbacks();
    }

    void EditorCameraMovementComponent::EngineUpdate(float32 InDeltaTime)
    {
        IComponent::EngineUpdate(InDeltaTime);

        if (!m_CanMove || !IsValidParent())
        {
            return;
        }

        GameObject* EditorCameraObject = GetParentObjectRaw();

        if (Math::LengthSquared(m_MovementVectorInput) >= 1.0f)
        {
            EditorCameraObject->AddLocalOffset(Math::Normalize(m_MovementVectorInput) *
                m_CameraMovementProperties.MovementSpeed * InDeltaTime);
        }
        if (m_LookVectorInput != Vec2::Zero)
        {
            Vector3 RotationDegrees = EditorCameraObject->GetWorldRotationDegrees();
            RotationDegrees.x += -m_LookVectorInput.y * m_CameraMovementProperties.RotationSpeed * InDeltaTime;
            RotationDegrees.y += -m_LookVectorInput.x * m_CameraMovementProperties.RotationSpeed * InDeltaTime;
            RotationDegrees.x = Math::ClampFloat(RotationDegrees.x, -m_MaxPitchAngle, m_MaxPitchAngle);
            EditorCameraObject->SetWorldRotation(RotationDegrees);
        }

        m_MovementVectorInput = Vec3::Zero;
        m_LookVectorInput = Vec2::Zero;
    }

    void EditorCameraMovementComponent::Shutdown()
    {
        UnBindCallbacks();
        IComponent::Shutdown();
    }

    void EditorCameraMovementComponent::BindCallbacks()
    {
        BindRightAxisMovement();
        BindUpAxisMovement();
        BindForwardAxisMovement();
        BindRotationMovement();
        BindSceneFocus();
    }

    void EditorCameraMovementComponent::UnBindCallbacks()
    {
        for (const InputBindingHandle& InputHandle: m_BoundInputBindings)
        {
            InputManager::Get().RemoveBinding(InputHandle);
        }
    }

    void EditorCameraMovementComponent::BindRightAxisMovement()
    {
        m_BoundInputBindings.Add(InputManager::Get().BindOnKeyEvent( {InputKey::D, KeyState::Triggered},
            InputLayer::Editor, this, &EditorCameraMovementComponent::OnMoveRightTriggered));
        m_BoundInputBindings.Add(InputManager::Get().BindOnKeyEvent( {InputKey::A, KeyState::Triggered},
            InputLayer::Editor, this, &EditorCameraMovementComponent::OnMoveLeftTriggered));
    }

    void EditorCameraMovementComponent::BindUpAxisMovement()
    {
        m_BoundInputBindings.Add(InputManager::Get().BindOnKeyEvent( {InputKey::E, KeyState::Triggered},
            InputLayer::Editor, this, &EditorCameraMovementComponent::OnMoveUpTriggered));
        m_BoundInputBindings.Add(InputManager::Get().BindOnKeyEvent( {InputKey::Q, KeyState::Triggered},
            InputLayer::Editor, this, &EditorCameraMovementComponent::OnMoveDownTriggered));
    }

    void EditorCameraMovementComponent::BindForwardAxisMovement()
    {
        m_BoundInputBindings.Add(InputManager::Get().BindOnKeyEvent( {InputKey::W, KeyState::Triggered},
            InputLayer::Editor, this, &EditorCameraMovementComponent::OnMoveForwardTriggered));
        m_BoundInputBindings.Add(InputManager::Get().BindOnKeyEvent( {InputKey::S, KeyState::Triggered},
            InputLayer::Editor, this, &EditorCameraMovementComponent::OnMoveBackwardTriggered));
    }

    void EditorCameraMovementComponent::BindRotationMovement()
    {
        m_BoundInputBindings.Add(InputManager::Get().BindOnMouseMovementEvent(InputLayer::Editor,
            this, &EditorCameraMovementComponent::OnRotationChangedTriggered));
    }

    void EditorCameraMovementComponent::BindSceneFocus()
    {
        m_BoundInputBindings.Add(InputManager::Get().BindOnMouseKeyEvent( {MouseInputKey::Right, KeyState::Started},
            InputLayer::Editor, this, &EditorCameraMovementComponent::OnSceneFocusStarted));
        m_BoundInputBindings.Add(InputManager::Get().BindOnMouseKeyEvent( {MouseInputKey::Right, KeyState::Released},
            InputLayer::Editor, this, &EditorCameraMovementComponent::OnSceneFocusEnded));
    }

    void EditorCameraMovementComponent::OnMoveRightTriggered()
    {
        m_MovementVectorInput.x += 1.0f;
    }

    void EditorCameraMovementComponent::OnMoveLeftTriggered()
    {
        m_MovementVectorInput.x -= 1.0f;
    }

    void EditorCameraMovementComponent::OnMoveUpTriggered()
    {
        m_MovementVectorInput.y += 1.0f;
    }

    void EditorCameraMovementComponent::OnMoveDownTriggered()
    {
        m_MovementVectorInput.y -= 1.0f;
    }

    void EditorCameraMovementComponent::OnMoveForwardTriggered()
    {
        m_MovementVectorInput.z -= 1.0f;
    }

    void EditorCameraMovementComponent::OnMoveBackwardTriggered()
    {
        m_MovementVectorInput.z += 1.0f;
    }

    void EditorCameraMovementComponent::OnRotationChangedTriggered(const Vector2& InMouseOffset)
    {
        m_LookVectorInput = InMouseOffset;
    }

    void EditorCameraMovementComponent::OnSceneFocusStarted()
    {
        m_CanMove = true;
        // MintEngine::Get().GetWindow().SetCursorEnabled(false);
    }

    void EditorCameraMovementComponent::OnSceneFocusEnded()
    {
        m_CanMove = false;
        // MintEngine::Get().GetWindow().SetCursorEnabled(true);
    }
}
