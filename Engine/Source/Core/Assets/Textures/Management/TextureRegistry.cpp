
#include "Core/Assets/Textures/Management/TextureRegistry.h"
#include "Core/Assets/Textures/Management/TextureHandle.h"
#include "Core/Assets/Textures/Management/TextureMetaData.h"


namespace Mint::Core
{
    void TextureRegistry::Init()
    {
        RegisterDefaultEngineTextures();
        MT_LOG_INFO("Init");
    }

    const TextureMetaData& TextureRegistry::GetTextureMetaData(const TextureHandle& InTextureHandle)
    {
        CHECK_MESSAGE(Get().m_TextureRegistry.contains(InTextureHandle.GetID()), "Cannot Find Texture!");
        return Get().m_TextureRegistry[InTextureHandle.GetID()];
    }

    TArray<const TextureMetaData*> TextureRegistry::GetAllTexturesMetaData()
    {
        TArray<const TextureMetaData*> TexturesMetaData;
        TexturesMetaData.Reserve(Get().m_TextureRegistry.size());

        for (const auto& Element: Get().m_TextureRegistry)
        {
            TexturesMetaData.Add(&Element.second);
        }

        return TexturesMetaData;
    }

    void TextureRegistry::RegisterDefaultEngineTextures()
    {
        AddTextureToRegistry(TextureMetaData::DefaultAlbedo);
        TextureHandle::DefaultAlbedo = TextureHandle::CreateHandleFromMetaData(TextureMetaData::DefaultAlbedo);

        AddTextureToRegistry(TextureMetaData::DefaultSpecular);
        TextureHandle::DefaultSpecular = TextureHandle::CreateHandleFromMetaData(TextureMetaData::DefaultSpecular);


        AddTextureToRegistry(TextureMetaData::BrickAlbedo);
        TextureHandle::BrickAlbedo = TextureHandle::CreateHandleFromMetaData(TextureMetaData::BrickAlbedo);

        AddTextureToRegistry(TextureMetaData::BrickSpecular);
        TextureHandle::BrickSpecular = TextureHandle::CreateHandleFromMetaData(TextureMetaData::BrickSpecular);


        AddTextureToRegistry(TextureMetaData::StoneAlbedo);
        TextureHandle::StoneAlbedo = TextureHandle::CreateHandleFromMetaData(TextureMetaData::StoneAlbedo);

        AddTextureToRegistry(TextureMetaData::StoneSpecular);
        TextureHandle::StoneSpecular = TextureHandle::CreateHandleFromMetaData(TextureMetaData::StoneSpecular);


        AddTextureToRegistry(TextureMetaData::CrateAlbedo);
        TextureHandle::CrateAlbedo = TextureHandle::CreateHandleFromMetaData(TextureMetaData::CrateAlbedo);

        AddTextureToRegistry(TextureMetaData::CrateSpecular);
        TextureHandle::CrateSpecular = TextureHandle::CreateHandleFromMetaData(TextureMetaData::CrateSpecular);

        AddTextureToRegistry(TextureMetaData::StartGame);
        AddTextureToRegistry(TextureMetaData::WinGame);
        AddTextureToRegistry(TextureMetaData::LoseGame);
    }

    void TextureRegistry::AddTextureToRegistry(const TextureMetaData &InTextureMetaData)
    {
        auto Success = m_TextureRegistry.try_emplace(InTextureMetaData.ID, InTextureMetaData);
        ASSERT(Success.second);
    }
}
