#pragma once

#include "Component.h"
#include "Core/Input/InputBinding.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    struct EditorCameraMovementProperties
    {
        float32 MovementSpeed = 75.0f;
        float32 RotationSpeed = 150.0f;
    };


    class EditorCameraMovementComponent: public IComponent
    {
        DECLARE_COMPONENT(EditorCameraMovementComponent);

        public:
            EditorCameraMovementComponent() = default;
            ~EditorCameraMovementComponent() override = default;

            void Init(GameObject* InGameObject) override;
            void EngineUpdate(float32 InDeltaTime) override;
            void Shutdown() override;

            void SetCameraMovementSpeed(float32 InCameraMovementSpeed)
                { m_CameraMovementProperties.MovementSpeed = InCameraMovementSpeed; }
            void SetCameraRotationSpeed(float32 InCameraRotationSpeed)
                {m_CameraMovementProperties.RotationSpeed = InCameraRotationSpeed;}

            NO_DISCARD FORCEINLINE EditorCameraMovementProperties GetMovementProperties()
                { return m_CameraMovementProperties; }
            NO_DISCARD FORCEINLINE const EditorCameraMovementProperties& GetMovementProperties() const
                { return m_CameraMovementProperties; }

        private:

            void BindCallbacks();
            void UnBindCallbacks();

            void BindRightAxisMovement();
            void BindUpAxisMovement();
            void BindForwardAxisMovement();
            void BindRotationMovement();
            void BindSceneFocus();


            void OnMoveRightTriggered();
            void OnMoveLeftTriggered();

            void OnMoveUpTriggered();
            void OnMoveDownTriggered();

            void OnMoveForwardTriggered();
            void OnMoveBackwardTriggered();

            void OnRotationChangedTriggered(const Vector2& InMouseOffset);

            void OnSceneFocusStarted();
            void OnSceneFocusEnded();


            bool m_CanMove = false;

            Vector3 m_MovementVectorInput = Vec3::Zero;
            Vector2 m_LookVectorInput = Vec2::Zero;

            EditorCameraMovementProperties m_CameraMovementProperties = EditorCameraMovementProperties();

            TArray<InputBindingHandle> m_BoundInputBindings;

            const int32 m_InputBindingCount = 9;
            const float32 m_MaxPitchAngle = 89.9f;
    };
}