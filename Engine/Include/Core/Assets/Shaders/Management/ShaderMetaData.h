#pragma once

#include "Core/Assets/Utilities/AssetEnums.h"
#include "Core/Utilities/Constants.h"
#include "Core/Utilities/Constants.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    enum class MaterialPropertyType: uint8
    {
        None,
        Bool, Int, Float,
        Vec2, Vec3, Vec4,
        Mat3, Mat4,
        Texture
    };

    enum class UniformBindingType: uint8
    {
        None,

        ModelMatrix,
        ViewProjectionMatrix,

        ObjectContext,
        SceneContext,

        DirectionalLight,
        PointLights,

        DirectionalLightShadow,

        FrameContext
    };


    struct ShaderPropertyTypeMetaData
    {
        String Name;
        MaterialPropertyType Type = MaterialPropertyType::None;
    };

    struct ShaderMetaData
    {
        uint32 ID;
        String Name;
        String VertexPath;
        String FragmentPath;
        AssetLoadContext LoadContext = AssetLoadContext::Runtime;

        TArray<ShaderPropertyTypeMetaData> MaterialProperties;
        TArray<UniformBindingType> UniformBindings;

        static ShaderMetaData Lit;
        static ShaderMetaData Unlit;
        static ShaderMetaData Normal;
        static ShaderMetaData UV;
    };

    inline ShaderMetaData ShaderMetaData::Lit = {
        1,
        "Lit",
        Paths::Shaders::Lit::Vertex,
        Paths::Shaders::Lit::Fragment,
        AssetLoadContext::Engine,
        {
            {Names::MaterialProperties::BaseColor, MaterialPropertyType::Vec3},
            {Names::MaterialProperties::AlbedoTexture, MaterialPropertyType::Texture},
            {Names::MaterialProperties::SpecularTexture, MaterialPropertyType::Texture},
            {Names::MaterialProperties::SpecularPower, MaterialPropertyType::Float},
        },
        {UniformBindingType::ObjectContext, UniformBindingType::SceneContext,
            UniformBindingType::DirectionalLight, UniformBindingType::PointLights, UniformBindingType::DirectionalLightShadow},
    };

    inline ShaderMetaData ShaderMetaData::Unlit = {
        2,
        "Unlit",
        Paths::Shaders::Unlit::Vertex,
        Paths::Shaders::Unlit::Fragment,
        AssetLoadContext::Engine,
        {
                {Names::MaterialProperties::BaseColor, MaterialPropertyType::Vec3},
                {Names::MaterialProperties::AlbedoTexture, MaterialPropertyType::Texture},
        },
{UniformBindingType::ModelMatrix, UniformBindingType::ViewProjectionMatrix},
    };

    inline ShaderMetaData ShaderMetaData::Normal = {
        3,
        "Normal",
        Paths::Shaders::Debug::Normal::Vertex,
        Paths::Shaders::Debug::Normal::Fragment,
        AssetLoadContext::Engine,
{},
{UniformBindingType::ObjectContext, UniformBindingType::ViewProjectionMatrix},
    };

    inline ShaderMetaData ShaderMetaData::UV = {
        4,
        "UV",
        Paths::Shaders::Debug::UV::Vertex,
        Paths::Shaders::Debug::UV::Fragment,
        AssetLoadContext::Engine,
{},
{UniformBindingType::ModelMatrix, UniformBindingType::ViewProjectionMatrix},
    };
}
