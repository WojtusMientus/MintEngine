#pragma once

#include "Core/Assets/Utilities/AssetEnums.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    enum class TextureType: uint8
    {
        None,
        Texture2D
    };

    struct TextureMetaData
    {
        uint32 ID;
        String Name;
        String Path;
        TextureType Type = TextureType::None;
        AssetLoadContext LoadContext = AssetLoadContext::Runtime;

        static TextureMetaData DefaultAlbedo;
        static TextureMetaData DefaultSpecular;
    };

    inline TextureMetaData TextureMetaData::DefaultAlbedo = {

        1,
        "Default Albedo",
        Paths::Textures::Albedo,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::DefaultSpecular = {

        2,
        "Default Specular",
        Paths::Textures::Specular,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

}
