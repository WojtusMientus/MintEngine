#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "TextureMetaData.h"


namespace Mint::Core
{
    struct TextureHandle;

    class TextureRegistry: public ISubsystem<TextureRegistry>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(TextureRegistry)

        public:
            TextureRegistry() = default;
            ~TextureRegistry() override = default;

            void Init() override;

            static const TextureMetaData& GetTextureMetaData(const TextureHandle& InTextureHandle);
            static TArray<const TextureMetaData*> GetAllTexturesMetaData();

        private:

            void RegisterDefaultEngineTextures();
            void AddTextureToRegistry(const TextureMetaData& InTextureMetaData);

            TMap<uint32, TextureMetaData> m_TextureRegistry;
    };
}