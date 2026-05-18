
#include "Core/Assets/Shaders/Management/ShaderLoader.h"
#include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Assets/Shaders/Shader.h"
#include <fstream>

#include "Core/Assets/Utilities/AssetUtils.h"


namespace Mint::Core
{
    TUniquePtr<Shader> ShaderLoader::LoadShader(const ShaderMetaData& InShaderToLoad)
    {
        ShaderInitData InitShaderData;
        InitShaderData.VertexShaderCode = LoadShaderCodeFromPath(InShaderToLoad.VertexPath, InShaderToLoad.LoadContext);
        InitShaderData.FragmentShaderCode = LoadShaderCodeFromPath(InShaderToLoad.FragmentPath, InShaderToLoad.LoadContext);

        InitShaderData.Handle = ShaderHandle::CreateHandleFromMetaData(InShaderToLoad);

        InitShaderData.UniformBindings = InShaderToLoad.UniformBindings;

        TUniquePtr<Shader> LoadedShader = std::make_unique<Shader>();
        LoadedShader->InitShader(InitShaderData);

        MT_LOG_STATIC(Info, "Shader Loaded: {}, {}, {}", InShaderToLoad.Name,
            InShaderToLoad.VertexPath, InShaderToLoad.FragmentPath);

        return LoadedShader;
    }

    String ShaderLoader::LoadShaderCodeFromPath(const String& InShaderPath, AssetLoadContext InContext)
    {
        std::ifstream ShaderFileStream;
        std::stringstream ShaderStream;

        ShaderFileStream.open(InShaderPath);
        AssetUtils::HandleAssetLoadFailure(ShaderFileStream.is_open(), InContext,
            "Couldn't find shader under path: {}", InShaderPath);

        ShaderStream << ShaderFileStream.rdbuf();
        ShaderFileStream.close();

        return ShaderStream.str();
    }
}
