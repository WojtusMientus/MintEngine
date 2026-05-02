#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "Core/Assets/Shaders/Shader.h"


namespace Mint::Core
{
    struct ShaderPropertyTypeMetaData;
    struct ShaderMetaData;
    struct ShaderHandle;

    class ShaderManager: public ISubsystem<ShaderManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(ShaderManager)

        public:
            ShaderManager() = default;
            ~ShaderManager() override {}

            void PostInit() override;

            static ShaderHandle ResolveShaderHandle(const ShaderHandle& InShaderHandle);
            static void EnsureShaderLoaded(const ShaderHandle& InShaderHandle);
            static Shader* GetShader(const ShaderHandle& InShaderHandle);


            NO_DISCARD static bool IsLoaded(const ShaderHandle& InShaderHandle);

        private:

            TMap<uint32, TUniquePtr<Shader>> m_LoadedShaders;

    };
}