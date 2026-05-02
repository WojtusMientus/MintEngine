#pragma once

#include "Core/Game/Components/CameraComponent.h"
#include "Core/Game/Components/EditorCameraMovementComponent.h"
#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class CameraSettingsMenuUI: public IEditorUI
    {
        DEFINE_LOG_CATEGORY(CameraSettingsUI);

        public:
            CameraSettingsMenuUI() = default;
            ~CameraSettingsMenuUI() override;

            void PostInit() override;
            void ImGuiUpdate(float32 InDeltaTime) override;

        private:

            void InitializeStartingValues();

            void CreateAlignedLabel(const char* InLabelName, uint32 InSecondItemWidth = 120);

            void CreateCameraTypeUI();

            void CreatePerspectiveFOVUI();
            void CreatePerspectiveAspectRatioUI();
            void CreateOrthographicSizeUI();

            void CreateNearPlaneUI();
            void CreateFarPlaneUI();

            void CreateFlyingSpeedUI();
            void CreateRotatingSpeedUI();

            NO_DISCARD float32 GetFloatDrag2PropertyWidth() const;
            void CreateSeparatorBetweenDragFloats();


            TWeakObjectPtr<CameraComponent> m_EditorCameraComponent = nullptr;
            TWeakObjectPtr<EditorCameraMovementComponent> m_EditorCameraMovementComponent = nullptr;

            CameraProperties m_EditorCameraProperties = CameraProperties();
            EditorCameraMovementProperties m_EditorCameraMovementProperties = EditorCameraMovementProperties();

            uint32 m_LabelWidth = 120;
            uint32 m_SecondItemWidth = 120;

            TArray<const char*> m_CameraTypesNames = {"Perspective", "Orthographic"};
            TArray<CameraType> m_CameraTypes = { CameraType::Perspective, CameraType::Orthographic};
            int32 m_CameraTypeConvertedToInt = 0;
    };
}