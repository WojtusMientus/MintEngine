#pragma once

#include "Core/Assets/Utilities/AssetEnums.h"
#include "Core/Utilities/Constants.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    enum class ShaderPropertyType: uint8
    {
        None,
        Bool, Int, Float,
        Vec2, Vec3, Vec4,
        Mat3, Mat4,
        Texture
    };

    struct ShaderPropertyTypeMetaData
    {
        String Name;
        ShaderPropertyType Type = ShaderPropertyType::None;
    };

    struct ShaderMetaData
    {
        uint32 ID;
        String Name;
        String VertexPath;
        String FragmentPath;
        AssetLoadContext LoadContext = AssetLoadContext::Runtime;
        TArray<ShaderPropertyTypeMetaData> Properties;

        static ShaderMetaData Default;
        static ShaderMetaData Unlit;
        static ShaderMetaData Normal;
        static ShaderMetaData UV;
    };

    inline ShaderMetaData ShaderMetaData::Default = {

        1,
        "Default",
        Paths::Shaders::Default::Vertex,
        Paths::Shaders::Default::Fragment,
        AssetLoadContext::Engine,
        {
            {Names::ShaderProperties::BaseColor, ShaderPropertyType::Vec4},
            {Names::ShaderProperties::DiffuseTextureName, ShaderPropertyType::Texture},
            {Names::ShaderProperties::SpecularTextureName, ShaderPropertyType::Texture}
        }
    };

    inline ShaderMetaData ShaderMetaData::Unlit = {

        2,
        "Unlit",
        Paths::Shaders::Unlit::Vertex,
        Paths::Shaders::Unlit::Fragment,
        AssetLoadContext::Engine,
        {
                {Names::ShaderProperties::BaseColor, ShaderPropertyType::Vec4},
                {Names::ShaderProperties::DiffuseTextureName, ShaderPropertyType::Texture},
        }
    };

    inline ShaderMetaData ShaderMetaData::Normal = {

        3,
        "Normal",
        Paths::Shaders::Debug::Normal::Vertex,
        Paths::Shaders::Debug::Normal::Fragment,
        AssetLoadContext::Engine,
        {}
    };

    inline ShaderMetaData ShaderMetaData::UV = {

        4,
        "UV",
        Paths::Shaders::Debug::UV::Vertex,
        Paths::Shaders::Debug::UV::Fragment,
        AssetLoadContext::Engine,
{}
    };
}
