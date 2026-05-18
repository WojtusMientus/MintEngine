#pragma once

#include "Core/Assets/Models/Management/ModelMetaData.h"
#include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct TextureMetaData;
    class TextureShaderProperty;
    class Vector4ShaderProperty;
    class Vector3ShaderProperty;
    class Vector2ShaderProperty;
    class FloatShaderProperty;
    class IntShaderProperty;
    class BoolShaderProperty;
    class IMaterialProperty;
    class MeshComponent;


    class MeshComponentDrawer
    {
        public:

            static void DrawComponent(MeshComponent& InMeshComponent);

        private:

            static void UpdateCachedModelMetadata();
            static void UpdateCachedShaderMetadata();
            static void UpdateCachedTextureMetadata();


            static void DrawMeshUI(MeshComponent& InMeshComponent);

            static void DrawMeshLabel();
            static void DrawMeshComboBox(MeshComponent& InMeshComponent);

            static void DrawMeshCastShadowCheckbox(MeshComponent& InMeshComponent);

            static void DrawShaderUI(MeshComponent& InMeshComponent);

            static void DrawShaderLabel();
            static void DrawShaderComboBox(MeshComponent& InMeshComponent);

            static void DrawShaderProperties(MeshComponent& InMeshComponent);
            static void DetermineShaderPropertyType(IMaterialProperty* InShaderProperty);


            static void DrawBoolShaderProperty(BoolShaderProperty* InBoolShaderProperty);

            static void DrawIntShaderProperty(IntShaderProperty* InIntShaderProperty);
            static void DrawFloatShaderProperty(FloatShaderProperty* InFloatShaderProperty);

            static void DrawVector2ShaderProperty(Vector2ShaderProperty* InVector2ShaderProperty);
            static void DrawVector3ShaderProperty(Vector3ShaderProperty* InVector3ShaderProperty);
            static void DrawVector4ShaderProperty(Vector4ShaderProperty* InVector4ShaderProperty);

            static void DrawTextureShaderProperty(TextureShaderProperty* InTextureShaderProperty);

            static void DrawLabelInternal(const char* InLabel);
            static const char* GetMaterialPropertyName(const String& InOriginalName);
            static void DrawEmptyRow(float32 InRowHeight);


            inline static TArray<const ModelMetaData*> m_ModelRegistryMetadata;
            inline static TArray<const ShaderMetaData*> m_ShaderRegistryMetaData;
            inline static TArray<const TextureMetaData*> m_TextureRegistryMetaData;

            inline static bool m_IsCachedModelArrayExpired = true;
            inline static bool m_IsCachedShaderArrayExpired = true;
            inline static bool m_IsCachedTextureArrayExpired = true;
    };
}