#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "ShaderMetaData.h"


namespace Mint::Core
{
    struct ShaderHandle;

    class ShaderRegistry: public ISubsystem<ShaderRegistry>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(ShaderRegistry)

        public:
            ShaderRegistry() = default;
            ~ShaderRegistry() override = default;

            void Init() override;

            static const ShaderMetaData& GetShaderMetaData(const ShaderHandle& InShaderHandle);
            static const TArray<ShaderPropertyTypeMetaData>& GetShaderPropertiesMetaData(const ShaderHandle& InShaderHandle);
            static TArray<const ShaderMetaData*> GetAllShadersMetaData();

        private:
            void RegisterDefaultEngineShaders();
            void AddShaderToRegistry(const ShaderMetaData& InShaderMetaData);

            TMap<uint32, ShaderMetaData> m_ShaderRegistry;
    };
}