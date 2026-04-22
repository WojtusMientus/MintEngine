#pragma once

#include "Core/Assets/Utilities/AssetUtils.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Shader;
    struct ShaderMetaData;

    class ShaderLoader
    {
        DEFINE_STATIC_LOG_CATEGORY(ShaderLoader)

        public:
            ShaderLoader() = default;
            ~ShaderLoader() = default;

            static TUniquePtr<Shader> LoadShader(const ShaderMetaData& InShaderToLoad);

        private:

            static String LoadShaderCodeFromPath(const String& InShaderPath, AssetLoadContext InContext);
    };
}