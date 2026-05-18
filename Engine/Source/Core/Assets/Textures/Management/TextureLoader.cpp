
#include "Core/Assets/Textures/Management/TextureLoader.h"
#include "Core/Assets/Textures/Management/TextureMetaData.h"
#include "Core/Assets/Textures/Texture2D.h"
#include "Core/Assets/Textures/TextureUtils.h"
#include "Core/Assets/Utilities/AssetUtils.h"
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

        int32 ChannelCount;
        stbi_set_flip_vertically_on_load(true);

        InitTextureData.TextureData = stbi_load(InTextureToLoad.Path.c_str(), &InitTextureData.Width,
            &InitTextureData.Height, &ChannelCount, 0);

        AssetUtils::HandleAssetLoadFailure(InitTextureData.TextureData != nullptr,
            InTextureToLoad.LoadContext, "Couldn't find texture under path: {}", InTextureToLoad.Path);

        InitTextureData.Format = TextureUtils::ConvertChannelCountToFormatInternal(ChannelCount);

        TUniquePtr<Texture2D> LoadedTexture = std::make_unique<Texture2D>();
        LoadedTexture->Init(InitTextureData);
        stbi_image_free(InitTextureData.TextureData);

        MT_LOG_STATIC(Info, "Texture Loaded: {} - {}", InTextureToLoad.Name, InTextureToLoad.Path);

        return LoadedTexture;
    }
}
