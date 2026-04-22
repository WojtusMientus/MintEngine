
#include "Core/Assets/Textures/Management/TextureLoader.h"
#include "Core/Assets/Textures/Management/TextureMetaData.h"
#include "Core/Assets/Textures/Texture2D.h"
#include "Core/Assets/Utilities/AssetUtils.h"
#include "glad/glad.h"
#include "stbi/stb_image.h"


namespace Mint::Core
{
    TUniquePtr<Texture> TextureLoader::LoadTexture(const TextureMetaData& InTextureToLoad)
    {
        switch (InTextureToLoad.Type)
        {
            case TextureType::None: return nullptr;
            case TextureType::Texture2D: return LoadTexture2D(InTextureToLoad);
            default: return nullptr;
        }
    }

    TUniquePtr<Texture2D> TextureLoader::LoadTexture2D(const TextureMetaData& InTextureToLoad)
    {
        Texture2DInitData InitTextureData;
        InitTextureData.Wrapping = WrappingToGLFW(TextureWrapping::Repeat);
        InitTextureData.Filtering = FilteringToGLFW(TextureFiltering::Nearest);

        int32 ChannelCount;
        stbi_set_flip_vertically_on_load(true);

        InitTextureData.LoadedTextureData = stbi_load(InTextureToLoad.Path.c_str(), &InitTextureData.Width,
            &InitTextureData.Height, &ChannelCount, 0);

        AssetUtils::HandleAssetLoadFailure(InitTextureData.LoadedTextureData != nullptr,
            InTextureToLoad.LoadContext, "Couldn't find texture under path: {}", InTextureToLoad.Path);

        InitTextureData.Format = ChannelCountToGLFW(ChannelCount);

        TUniquePtr<Texture2D> LoadedTexture = std::make_unique<Texture2D>();
        LoadedTexture->Init(InitTextureData);
        stbi_image_free(InitTextureData.LoadedTextureData);

        MT_LOG_STATIC(Info, "Texture Loaded: {} - {}", InTextureToLoad.Name, InTextureToLoad.Path);

        return LoadedTexture;
    }

    uint32 TextureLoader::ChannelCountToGLFW(int32 InChannelCount)
    {
        switch (InChannelCount)
        {
            case 1: return GL_RED;
            case 3: return GL_RGB;
            case 4: return GL_RGBA;
        }

        return GL_RGB;
    }

    int32 TextureLoader::FilteringToGLFW(TextureFiltering InFiltering)
    {
        switch (InFiltering)
        {
            case TextureFiltering::Linear: return GL_LINEAR;
            case TextureFiltering::Nearest: return GL_NEAREST;
        }

        return GL_NEAREST;
    }

    int32 TextureLoader::WrappingToGLFW(TextureWrapping InWrapping)
    {
        switch (InWrapping)
        {
            case TextureWrapping::Clamp: return GL_CLAMP_TO_EDGE;
            case TextureWrapping::Repeat: return GL_REPEAT;
        }

        return GL_REPEAT;
    }
}
