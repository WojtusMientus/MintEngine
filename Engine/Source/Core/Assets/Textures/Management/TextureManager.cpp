
#include "Core/Assets/Textures/Management/TextureManager.h"
#include "Core/Assets/Textures/Management/TextureHandle.h"
#include "Core/Assets/Textures/Management/TextureLoader.h"
#include "Core/Assets/Textures/Management/TextureRegistry.h"


namespace Mint::Core
{
    void TextureManager::PostInit()
    {
        TArray<const TextureMetaData*> TexturesMetaData = TextureRegistry::GetAllTexturesMetaData();

        for (const TextureMetaData* TextureMetaData : TexturesMetaData)
        {
            if (TextureMetaData->LoadContext == AssetLoadContext::Engine)
            {
                TUniquePtr<Texture> LoadedTexture = TextureLoader::LoadTexture(*TextureMetaData);
                Get().m_LoadedTextures[TextureMetaData->ID] = std::move(LoadedTexture);
            }
        }
    }

    TextureHandle TextureManager::ResolveTextureHandle(const TextureHandle& InTextureHandle)
    {
        if (!Get().m_LoadedTextures.contains(InTextureHandle.GetID()))
        {
            return TextureHandle::DefaultAlbedo;
        }

        return InTextureHandle;
    }

    void TextureManager::EnsureTextureLoaded(const TextureHandle& InTextureHandle)
    {
        if (!IsLoaded(InTextureHandle))
        {
            TUniquePtr<Texture> LoadedTexture = TextureLoader::LoadTexture(TextureRegistry::GetTextureMetaData(InTextureHandle));
            Get().m_LoadedTextures[InTextureHandle.GetID()] = std::move(LoadedTexture);
        }
    }

    Texture* TextureManager::GetTexture(const TextureHandle& InTextureHandle)
    {
        auto FoundTexture = Get().m_LoadedTextures.find(InTextureHandle.GetID());
        CHECK_MESSAGE(FoundTexture != Get().m_LoadedTextures.end() && FoundTexture->second != nullptr, "Couldn't find Texture!");

        return FoundTexture->second.get();
    }

    bool TextureManager::IsLoaded(const TextureHandle& InTextureHandle)
    {
        return Get().m_LoadedTextures.contains(InTextureHandle.GetID());
    }
}
