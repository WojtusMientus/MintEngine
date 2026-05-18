
#include "Core/Editor/Drawers/Components/MeshComponentDrawer.h"
#include "Core/Assets/Models/Management/ModelRegistry.h"
#include "Core/Assets/Shaders/Management/ShaderRegistry.h"
#include "Core/Editor/Drawers/Utility/DrawersConstants.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Editor/Drawers/Components/TransformComponentDrawer.h"
#include "Core/Game/Components/MeshComponent.h"
#include "imgui.h"
#include "Core/Assets/Textures/Management/TextureRegistry.h"
#include "gtc/type_ptr.hpp"


namespace Mint::Core
{
    void MeshComponentDrawer::DrawComponent(MeshComponent& InMeshComponent)
    {
        GeneralTabDrawer::DrawComponentGeneralTab(InMeshComponent);
        TransformComponentDrawer::DrawComponentTransform(InMeshComponent.GetLocalTransform());

        UpdateCachedModelMetadata();
        UpdateCachedShaderMetadata();
        UpdateCachedTextureMetadata();

        if (ImGui::CollapsingHeader("Mesh Component", ImGuiTreeNodeFlags_DefaultOpen))
        {
            DrawMeshUI(InMeshComponent);
            ImGui::Separator();
            DrawShaderUI(InMeshComponent);
        }
    }

    void MeshComponentDrawer::UpdateCachedModelMetadata()
    {
        if (!m_IsCachedModelArrayExpired)
        {
            return;
        }

        m_ModelRegistryMetadata = ModelRegistry::GetAllModelsMetaData();
        m_IsCachedModelArrayExpired = false;
    }

    void MeshComponentDrawer::UpdateCachedShaderMetadata()
    {
        if (!m_IsCachedShaderArrayExpired)
        {
            return;
        }

        m_ShaderRegistryMetaData = ShaderRegistry::GetAllShadersMetaData();
        m_IsCachedShaderArrayExpired = false;
    }

    void MeshComponentDrawer::UpdateCachedTextureMetadata()
    {
        if (!m_IsCachedTextureArrayExpired)
        {
            return;
        }

        m_TextureRegistryMetaData = TextureRegistry::GetAllTexturesMetaData();
        m_IsCachedTextureArrayExpired = false;
    }

    void MeshComponentDrawer::DrawMeshUI(MeshComponent& InMeshComponent)
    {
        if (ImGui::BeginTable("MeshTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
        {
            ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
            ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

            DrawMeshLabel();
            DrawMeshComboBox(InMeshComponent);
            DrawMeshCastShadowCheckbox(InMeshComponent);

            ImGui::EndTable();
        }
    }

    void MeshComponentDrawer::DrawMeshLabel()
    {
        DrawLabelInternal("Mesh");
    }

    void MeshComponentDrawer::DrawMeshComboBox(MeshComponent& InMeshComponent)
    {
        ImGui::TableNextColumn();

        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        const ModelMetaData& MeshComponentsModelMetaData = ModelRegistry::GetModelMetaData(InMeshComponent.GetModelHandle());

        if (ImGui::BeginCombo("##MeshHandles", MeshComponentsModelMetaData.Name.c_str()))
        {
            for (int32 Index = 0; Index < m_ModelRegistryMetadata.Num(); Index++)
            {
                const bool IsSelected = MeshComponentsModelMetaData.ID == m_ModelRegistryMetadata[Index]->ID;

                if (ImGui::Selectable(m_ModelRegistryMetadata[Index]->Name.c_str(), IsSelected))
                {
                    InMeshComponent.SetModelHandle(ModelHandle::CreateHandleFromMetaData(*m_ModelRegistryMetadata[Index]));
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void MeshComponentDrawer::DrawMeshCastShadowCheckbox(MeshComponent& InMeshComponent)
    {
        DrawLabelInternal("Cast Shadows");
        ImGui::TableNextColumn();

        bool CanCastShadowsCopy = InMeshComponent.CanCastShadows();

        if (ImGui::Checkbox("##CastShadows", &CanCastShadowsCopy))
        {
            InMeshComponent.SetCastShadowsEnabled(CanCastShadowsCopy);
        }
    }

    void MeshComponentDrawer::DrawShaderUI(MeshComponent& InMeshComponent)
    {
        if (ImGui::BeginTable("ShaderTable", 2, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV))
        {
            ImGui::TableSetupColumn("Name2", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::FirstColumnWeight);
            ImGui::TableSetupColumn("Value2", ImGuiTableColumnFlags_WidthStretch, DrawerConstants::SecondColumnWeight);

            DrawShaderLabel();
            DrawShaderComboBox(InMeshComponent);
            DrawShaderProperties(InMeshComponent);

            ImGui::EndTable();
        }
    }

    void MeshComponentDrawer::DrawShaderLabel()
    {
        DrawLabelInternal("Shader");
    }

    void MeshComponentDrawer::DrawShaderComboBox(MeshComponent& InMeshComponent)
    {
        ImGui::TableNextColumn();

        float32 AvailableX = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

        const Material* MeshComponentMaterial = InMeshComponent.GetMaterial();

        if (!IsValidRaw(MeshComponentMaterial))
        {
            return;
        }

        const ShaderMetaData& MeshComponentsShaderMetaData = ShaderRegistry::GetShaderMetaData(MeshComponentMaterial->GetShaderHandle());

        if (ImGui::BeginCombo("##ShaderHandles", MeshComponentsShaderMetaData.Name.c_str()))
        {
            for (int32 Index = 0; Index < m_ShaderRegistryMetaData.Num(); Index++)
            {
                const bool IsSelected = MeshComponentsShaderMetaData.ID == m_ShaderRegistryMetaData[Index]->ID;

                if (ImGui::Selectable(m_ShaderRegistryMetaData[Index]->Name.c_str(), IsSelected))
                {
                    InMeshComponent.SetShaderHandle(ShaderHandle::CreateHandleFromMetaData(*m_ShaderRegistryMetaData[Index]));
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void MeshComponentDrawer::DrawShaderProperties(MeshComponent& InMeshComponent)
    {
        TArray<IMaterialProperty*> ShaderProperties = InMeshComponent.GetMaterial()->GetPropertiesRaw();

        if (ShaderProperties.Num() > 0)
        {
            DrawEmptyRow(DrawerConstants::EmptyRowHeight);
        }

        for (IMaterialProperty* CurrentProperty: ShaderProperties)
        {
            if (!IsValidRaw(CurrentProperty))
            {
                continue;
            }

            ImGui::PushID(CurrentProperty);
            DrawLabelInternal(GetMaterialPropertyName(CurrentProperty->GetName()));

            ImGui::TableNextColumn();
            float32 AvailableX = ImGui::GetContentRegionAvail().x;
            ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

            DetermineShaderPropertyType(CurrentProperty);
            ImGui::PopID();
        }
    }


    void MeshComponentDrawer::DetermineShaderPropertyType(IMaterialProperty* InShaderProperty)
    {
        switch (InShaderProperty->GetPropertyType())
        {
            case MaterialPropertyType::Bool:
            {
                DrawBoolShaderProperty(static_cast<BoolShaderProperty*>(InShaderProperty));
                return;
            }
            case MaterialPropertyType::Int:
            {
                DrawIntShaderProperty(static_cast<IntShaderProperty*>(InShaderProperty));
                return;
            }
            case MaterialPropertyType::Float:
            {
                DrawFloatShaderProperty(static_cast<FloatShaderProperty*>(InShaderProperty));
                return;
            }
            case MaterialPropertyType::Vec2:
            {
                DrawVector2ShaderProperty(static_cast<Vector2ShaderProperty*>(InShaderProperty));
                return;
            }
            case MaterialPropertyType::Vec3:
            {
                DrawVector3ShaderProperty(static_cast<Vector3ShaderProperty*>(InShaderProperty));
                return;
            }
            case MaterialPropertyType::Vec4:
            {
                DrawVector4ShaderProperty(static_cast<Vector4ShaderProperty*>(InShaderProperty));
                return;
            }
            case MaterialPropertyType::Texture:
            {
                DrawTextureShaderProperty(static_cast<TextureShaderProperty*>(InShaderProperty));
                return;
            }
            default: { return; }
        }

    }

    void MeshComponentDrawer::DrawBoolShaderProperty(BoolShaderProperty* InBoolShaderProperty)
    {
        bool BoolShaderValueCopy = InBoolShaderProperty->GetPropertyValue();

        if (ImGui::Checkbox("##BoolProperty", &BoolShaderValueCopy))
        {
            InBoolShaderProperty->SetPropertyValue(BoolShaderValueCopy);
        }
    }

    void MeshComponentDrawer::DrawIntShaderProperty(IntShaderProperty* InIntShaderProperty)
    {
        int32 Int32ShaderValueCopy = InIntShaderProperty->GetPropertyValue();

        if (ImGui::DragInt("##Int32Property", &Int32ShaderValueCopy))
        {
            InIntShaderProperty->SetPropertyValue(Int32ShaderValueCopy);
        }
    }

    void MeshComponentDrawer::DrawFloatShaderProperty(FloatShaderProperty* InFloatShaderProperty)
    {
        float32 Float32ShaderValueCopy = InFloatShaderProperty->GetPropertyValue();

        if (ImGui::DragFloat("##Float32Property", &Float32ShaderValueCopy, 0.01f, 0, 1, "%.3f", ImGuiSliderFlags_AlwaysClamp))
        {
            InFloatShaderProperty->SetPropertyValue(Float32ShaderValueCopy);
        }
    }

    void MeshComponentDrawer::DrawVector2ShaderProperty(Vector2ShaderProperty* InVector2ShaderProperty)
    {
        Vector2 Vector2ShaderValueCopy = InVector2ShaderProperty->GetPropertyValue();

        if (ImGui::DragFloat2("##Vector2Property", glm::value_ptr(Vector2ShaderValueCopy)))
        {
            InVector2ShaderProperty->SetPropertyValue(Vector2ShaderValueCopy);
        }
    }

    void MeshComponentDrawer::DrawVector3ShaderProperty(Vector3ShaderProperty* InVector3ShaderProperty)
    {
        Vector3 Vector3ShaderValueCopy = InVector3ShaderProperty->GetPropertyValue();

        if (ImGui::ColorEdit3("##Vector3Property", glm::value_ptr(Vector3ShaderValueCopy)))
        {
            InVector3ShaderProperty->SetPropertyValue(Vector3ShaderValueCopy);
        }
    }

    void MeshComponentDrawer::DrawVector4ShaderProperty(Vector4ShaderProperty* InVector4ShaderProperty)
    {
        Vector4 Vector4ShaderValueCopy = InVector4ShaderProperty->GetPropertyValue();

        if (ImGui::ColorEdit4("##Vector4Property", glm::value_ptr(Vector4ShaderValueCopy)))
        {
            InVector4ShaderProperty->SetPropertyValue(Vector4ShaderValueCopy);
        }
    }

    void MeshComponentDrawer::DrawTextureShaderProperty(TextureShaderProperty* InTextureShaderProperty)
    {
        const TextureMetaData& TexturePropertyMetaData = TextureRegistry::GetTextureMetaData(InTextureShaderProperty->GetPropertyHandle());

        if (ImGui::BeginCombo("##TextureHandles", TexturePropertyMetaData.Name.c_str()))
        {
            for (int32 Index = 0; Index < m_TextureRegistryMetaData.Num(); Index++)
            {
                const bool IsSelected = TexturePropertyMetaData.ID == m_TextureRegistryMetaData[Index]->ID;

                if (ImGui::Selectable(m_TextureRegistryMetaData[Index]->Name.c_str(), IsSelected))
                {
                    InTextureShaderProperty->SetPropertyHandle(TextureHandle::CreateHandleFromMetaData(*m_TextureRegistryMetaData[Index]));
                }

                if (IsSelected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
    }

    void MeshComponentDrawer::DrawLabelInternal(const char* InLabel)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();

        ImGui::AlignTextToFramePadding();
        ImGui::Text(InLabel);
    }

    const char* MeshComponentDrawer::GetMaterialPropertyName(const String& InOriginalName)
    {
        const int32 DotPosition = InOriginalName.find_last_of('.');

        if (DotPosition == String::npos)
        {
            return InOriginalName.c_str();
        }
        return InOriginalName.c_str() + DotPosition + 1;
    }

    void MeshComponentDrawer::DrawEmptyRow(float32 InRowHeight)
    {
        ImGui::TableNextRow(0, InRowHeight);

        ImGui::TableNextColumn();
        ImGui::Dummy(ImVec2(0.0f, InRowHeight));

        ImGui::TableNextColumn();
        ImGui::Dummy(ImVec2(0.0f, InRowHeight));
    }
}
