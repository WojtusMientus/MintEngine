
#include "Core/Editor/CameraSettingsMenuUI.h"
#include "imgui.h"
#include "Core/Game/Scene/SceneManager.h"
#include "Core/Game/Scene/SceneUtils.h"


namespace Mint::Core
{
    CameraSettingsMenuUI::~CameraSettingsMenuUI() {}

    void CameraSettingsMenuUI::PostInit()
    {
        IEditorUI::PostInit();
        InitializeStartingValues();
    }

    void CameraSettingsMenuUI::ImGuiUpdate(float32 InDeltaTime)
    {
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("Camera Settings"))
            {
                CreateCameraTypeUI();

                if (m_EditorCameraProperties.CameraType == CameraType::Perspective)
                {
                    CreatePerspectiveFOVUI();
                    CreatePerspectiveAspectRatioUI();
                }
                else if (m_EditorCameraProperties.CameraType == CameraType::Orthographic)
                {
                    CreateOrthographicSizeUI();
                }

                CreateNearPlaneUI();
                CreateFarPlaneUI();

                ImGui::SeparatorText("Movement");

                CreateFlyingSpeedUI();
                CreateRotatingSpeedUI();

                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
    }

    void CameraSettingsMenuUI::InitializeStartingValues()
    {
        m_EditorCameraComponent = SceneUtils::GetCurrentSceneEditorCameraComponent();
        CHECK(m_EditorCameraComponent.IsValid());

        m_EditorCameraMovementComponent = SceneUtils::GetCurrentSceneEditorCameraMovementComponent();
        CHECK(m_EditorCameraMovementComponent.IsValid());

        m_EditorCameraProperties = m_EditorCameraComponent.Get()->GetCameraProperties();
        m_CameraTypeConvertedToInt = static_cast<int32>(m_EditorCameraProperties.CameraType);

        m_EditorCameraMovementProperties = m_EditorCameraMovementComponent.Get()->GetMovementProperties();
    }

    void CameraSettingsMenuUI::CreateAlignedLabel(const char* InLabelName, uint32 InSecondItemWidth)
    {
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(InLabelName);
        ImGui::SameLine();
        ImGui::SetCursorPosX(m_LabelWidth);
        ImGui::SetNextItemWidth(InSecondItemWidth);
    }

    void CameraSettingsMenuUI::CreateCameraTypeUI()
    {
        CreateAlignedLabel("Type", m_SecondItemWidth);
        if (ImGui::BeginCombo("##Type", m_CameraTypesNames[m_CameraTypeConvertedToInt]))
        {
            for (int32 Index = 0; Index < m_CameraTypesNames.Num(); Index++)
            {
                const bool IsSelected = m_CameraTypes[Index] == m_EditorCameraProperties.CameraType;
                if (ImGui::Selectable(m_CameraTypesNames[Index], IsSelected))
                {
                    m_EditorCameraProperties.CameraType = m_CameraTypes[Index];

                    if (m_EditorCameraComponent.IsValid())
                    {
                        m_EditorCameraComponent.Get()->SetCameraType(m_EditorCameraProperties.CameraType);
                        m_CameraTypeConvertedToInt = Index;
                    }
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void CameraSettingsMenuUI::CreatePerspectiveFOVUI()
    {
        CreateAlignedLabel("FOV", m_SecondItemWidth);

        if (ImGui::DragFloat("##FOV", &m_EditorCameraProperties.PerspectiveProperties.FOV,1, 30, 150, "%.0f"))
        {
            if (m_EditorCameraComponent.IsValid())
            {
                m_EditorCameraComponent.Get()->SetPerspectiveCameraFOV(m_EditorCameraProperties.PerspectiveProperties.FOV);
            }
        }
    }

    void CameraSettingsMenuUI::CreatePerspectiveAspectRatioUI()
    {
        CreateAlignedLabel("Aspect Ratio", GetFloatDrag2PropertyWidth());

        if (ImGui::DragFloat("##AspectRatio1", &m_EditorCameraProperties.PerspectiveProperties.Width, 1, 1, 2000, "%.0f"))
        {
            if (m_EditorCameraComponent.IsValid())
            {
                m_EditorCameraComponent.Get()->SetPerspectiveCameraWidth(m_EditorCameraProperties.PerspectiveProperties.Width);
            }
        }

        CreateSeparatorBetweenDragFloats();

        if (ImGui::DragFloat("##AspectRatio2", &m_EditorCameraProperties.PerspectiveProperties.Height, 1, 1, 2000, "%.0f"))
        {
            if (m_EditorCameraComponent.IsValid())
            {
                m_EditorCameraComponent.Get()->SetPerspectiveCameraHeight(m_EditorCameraProperties.PerspectiveProperties.Height);
            }
        }
    }

    void CameraSettingsMenuUI::CreateOrthographicSizeUI()
    {
        CreateAlignedLabel("Ortho Size", GetFloatDrag2PropertyWidth());

        if (ImGui::DragFloat("##OrthoSize1", &m_EditorCameraProperties.OrthographicProperties.Width, 1, 0.1f, 100, "%.1f"))
        {
            if (m_EditorCameraComponent.IsValid())
            {
                m_EditorCameraComponent.Get()->SetOrthoCameraWidth(m_EditorCameraProperties.OrthographicProperties.Width);
            }
        }

        CreateSeparatorBetweenDragFloats();

        if (ImGui::DragFloat("##OrthoSize2", &m_EditorCameraProperties.OrthographicProperties.Height, 1, 1, 2000, "%.0f"))
        {
            if (m_EditorCameraComponent.IsValid())
            {
                m_EditorCameraComponent.Get()->SetOrthoCameraHeight(m_EditorCameraProperties.OrthographicProperties.Height);
            }
        }
    }

    void CameraSettingsMenuUI::CreateNearPlaneUI()
    {
        CreateAlignedLabel("Near Plane", m_SecondItemWidth);

        if (ImGui::DragFloat("##NearPlane", &m_EditorCameraProperties.Near, 1, 0.1f, 1000, "%.1f"))
        {
            if (m_EditorCameraComponent.IsValid())
            {
                m_EditorCameraComponent.Get()->SetCameraNearPlane(m_EditorCameraProperties.Near);
            }
        }
    }

    void CameraSettingsMenuUI::CreateFarPlaneUI()
    {
        CreateAlignedLabel("Far Plane", m_SecondItemWidth);

        if (ImGui::DragFloat("##FarPlane", &m_EditorCameraProperties.Far, 1, 0.1f, 2000, "%.1f"))
        {
            if (m_EditorCameraComponent.IsValid())
            {
                m_EditorCameraComponent.Get()->SetCameraFarPlane(m_EditorCameraProperties.Far);
            }
        }
    }

    void CameraSettingsMenuUI::CreateFlyingSpeedUI()
    {
        CreateAlignedLabel("Flying Speed", m_SecondItemWidth);

        if (ImGui::DragFloat("##FlyingSpeed", &m_EditorCameraMovementProperties.MovementSpeed,
            1, 1.0f, 500, "%.1f"))
        {
            if (m_EditorCameraMovementComponent.IsValid())
            {
                m_EditorCameraMovementComponent.Get()->SetCameraMovementSpeed(m_EditorCameraMovementProperties.MovementSpeed);
            }
        }
    }

    void CameraSettingsMenuUI::CreateRotatingSpeedUI()
    {
        CreateAlignedLabel("Rotating Speed", m_SecondItemWidth);

        if (ImGui::DragFloat("##RotatingSpeed", &m_EditorCameraMovementProperties.RotationSpeed,
            1, 1.0f, 500, "%.1f"))
        {
            if (m_EditorCameraMovementComponent.IsValid())
            {
                m_EditorCameraMovementComponent.Get()->SetCameraRotationSpeed(m_EditorCameraMovementProperties.RotationSpeed);
            }
        }
    }

    float32 CameraSettingsMenuUI::GetFloatDrag2PropertyWidth() const
    {
        return m_SecondItemWidth / 2 - ImGui::GetStyle().ItemSpacing.x / 4;
    }

    void CameraSettingsMenuUI::CreateSeparatorBetweenDragFloats()
    {
        ImGui::SameLine();
        ImGui::SetCursorPosX(m_LabelWidth + m_SecondItemWidth / 2 + ImGui::GetStyle().ItemSpacing.x / 4);
        ImGui::SetNextItemWidth(GetFloatDrag2PropertyWidth());
    }
}
