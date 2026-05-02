
#include "Core/Editor//Drawers/MeshComponentDrawer.h"
#include "Core/Assets/Models/Management/ModelRegistry.h"
#include "Core/Assets/Shaders/Management/ShaderRegistry.h"
#include "Core/Editor/Drawers/DrawersConstants.h"
#include "Core/Editor/Drawers/GeneralTabDrawer.h"
#include "Core/Editor/Drawers/TransformComponentDrawer.h"
#include "Core/Game/Components/MeshComponent.h"
#include "imgui.h"
#include "Core/Assets/Textures/Management/TextureRegistry.h"
#include "gtc/type_ptr.hpp"


namespace Mint::Core
{
    void MeshComponentDrawer::DrawMeshComponent(MeshComponent& InMeshComponent)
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
        TArray<IShaderProperty*> ShaderProperties = InMeshComponent.GetMaterial()->GetPropertiesRaw();

        if (ShaderProperties.Num() > 0)
        {
            DrawEmptyRow(DrawerConstants::EmptyRowHeight);
        }

        for (IShaderProperty* CurrentProperty: ShaderProperties)
        {
            if (!IsValidRaw(CurrentProperty))
            {
                continue;
            }

            ImGui::PushID(CurrentProperty);
            DrawLabelInternal(CurrentProperty->GetName().c_str());

            ImGui::TableNextColumn();
            float32 AvailableX = ImGui::GetContentRegionAvail().x;
            ImGui::SetNextItemWidth(Math::Min(AvailableX, DrawerConstants::SecondColumnWidgetMaxSize));

            DetermineShaderPropertyType(CurrentProperty);
            ImGui::PopID();
        }
    }


    void MeshComponentDrawer::DetermineShaderPropertyType(IShaderProperty* InShaderProperty)
    {
        switch (InShaderProperty->GetPropertyType())
        {
            case ShaderPropertyType::Bool:
            {
                DrawBoolShaderProperty(static_cast<BoolShaderProperty*>(InShaderProperty));
                return;
            }
            case ShaderPropertyType::Int:
            {
                DrawIntShaderProperty(static_cast<IntShaderProperty*>(InShaderProperty));
                return;
            }
            case ShaderPropertyType::Float:
            {
                DrawFloatShaderProperty(static_cast<FloatShaderProperty*>(InShaderProperty));
                return;
            }
            case ShaderPropertyType::Vec2:
            {
                DrawVector2ShaderProperty(static_cast<Vector2ShaderProperty*>(InShaderProperty));
                return;
            }
            case ShaderPropertyType::Vec3:
            {
                DrawVector3ShaderProperty(static_cast<Vector3ShaderProperty*>(InShaderProperty));
                return;
            }
            case ShaderPropertyType::Vec4:
            {
                DrawVector4ShaderProperty(static_cast<Vector4ShaderProperty*>(InShaderProperty));
                return;
            }
            case ShaderPropertyType::Texture:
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

        if (ImGui::DragFloat("##Float32Property", &Float32ShaderValueCopy))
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

        if (ImGui::DragFloat3("##Vector3Property", glm::value_ptr(Vector3ShaderValueCopy)))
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
        const TextureMetaData& TexturePropertyMetaData = TextureRegistry::GetTextureMetaData(InTextureShaderProperty->GetPropertyValue());

        if (ImGui::BeginCombo("##TextureHandles", TexturePropertyMetaData.Name.c_str()))
        {
            for (int32 Index = 0; Index < m_TextureRegistryMetaData.Num(); Index++)
            {
                const bool IsSelected = TexturePropertyMetaData.ID == m_TextureRegistryMetaData[Index]->ID;

                if (ImGui::Selectable(m_TextureRegistryMetaData[Index]->Name.c_str(), IsSelected))
                {
                    InTextureShaderProperty->SetPropertyValue(TextureHandle::CreateHandleFromMetaData(*m_TextureRegistryMetaData[Index]));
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

    void MeshComponentDrawer::DrawEmptyRow(float32 InRowHeight)
    {
        ImGui::TableNextRow(0, InRowHeight);

        ImGui::TableNextColumn();
        ImGui::Dummy(ImVec2(0.0f, InRowHeight));

        ImGui::TableNextColumn();
        ImGui::Dummy(ImVec2(0.0f, InRowHeight));
    }
}
