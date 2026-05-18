
#include "Core/Assets/Shaders/ShaderUtils.h"
#include "Core/Assets/Shaders/Management/ShaderMetaData.h"


namespace Mint::Core
{
    ShaderMetaData ShaderUtils::CreateFinalScenePassShaderMetaData()
    {
        ShaderMetaData ScreenQuadShaderMetaData;

        ScreenQuadShaderMetaData.ID = -1;
        ScreenQuadShaderMetaData.VertexPath = Paths::Shaders::ScreenQuad::Vertex;
        ScreenQuadShaderMetaData.FragmentPath = Paths::Shaders::ScreenQuad::Fragment;
        ScreenQuadShaderMetaData.UniformBindings = {UniformBindingType::FrameContext};

        return ScreenQuadShaderMetaData;
    }

    ShaderMetaData ShaderUtils::CreateShadowPassShaderMetaData()
    {
        ShaderMetaData ShadowShaderMetaData;

        ShadowShaderMetaData.ID = -1;
        ShadowShaderMetaData.VertexPath = Paths::Shaders::Shadow::Vertex;
        ShadowShaderMetaData.FragmentPath = Paths::Shaders::Shadow::Fragment;
        ShadowShaderMetaData.UniformBindings = {UniformBindingType::ModelMatrix, UniformBindingType::DirectionalLightShadow};

        return ShadowShaderMetaData;
    }
}
