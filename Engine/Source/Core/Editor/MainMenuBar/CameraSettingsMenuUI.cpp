
#include "Core/Editor/MainMenuBar/CameraSettingsMenuUI.h"
#include "../../../../Include/Core/Editor/Drawers/Components/CameraComponentDrawer.h"
#include "../../../../Include/Core/Editor/Drawers/Components/CameraMovementComponentDrawer.h"
#include "Core/Game/Scene/SceneManager.h"
#include "Core/Game/Scene/SceneUtils.h"
#include "imgui.h"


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
        if (ImGui::BeginMenu("Camera Settings"))
        {
            ImGui::SeparatorText("Camera");
            CameraComponentDrawer::DrawCameraComponentMenuItem(*m_EditorCameraComponent.Get());

            ImGui::SeparatorText("Movement");
            CameraMovementComponentDrawer::DrawComponent(*m_EditorCameraMovementComponent.Get());

            ImGui::EndMenu();
        }
    }

    void CameraSettingsMenuUI::InitializeStartingValues()
    {
        m_EditorCameraComponent = SceneUtils::GetCurrentSceneEditorCameraComponent();
        CHECK(m_EditorCameraComponent.IsValid());

        m_EditorCameraMovementComponent = SceneUtils::GetCurrentSceneEditorCameraMovementComponent();
        CHECK(m_EditorCameraMovementComponent.IsValid());
    }
}
