#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct ShaderMetaData;

    struct ShaderUtils
    {
        public:
            static ShaderMetaData CreateFinalScenePassShaderMetaData();
            static ShaderMetaData CreateShadowPassShaderMetaData();

    };
}
