
#include "Core/Assets/Shaders/Management/ShaderManager.h"
#include "Core/Assets/Shaders/Management/ShaderHandle.h"
#include "Core/Assets/Shaders/Management/ShaderLoader.h"
#include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Assets/Shaders/Management/ShaderRegistry.h"


namespace Mint::Core
{
    void ShaderManager::PostInit()
    {
        TArray<const ShaderMetaData*> ShadersMetaDatas = ShaderRegistry::GetAllShadersMetaData();

        for (const ShaderMetaData* ShaderMetaData : ShadersMetaDatas)
        {
            if (ShaderMetaData->LoadContext == AssetLoadContext::Engine)
            {
                TUniquePtr<Shader> LoadedShader = ShaderLoader::LoadShader(*ShaderMetaData);
                Get().m_LoadedShaders[ShaderMetaData->ID] = std::move(LoadedShader);
            }
        }
    }

    void ShaderManager::EnsureShaderLoaded(const ShaderHandle &InShaderHandle)
    {
        if (!IsLoaded(InShaderHandle))
        {
            TUniquePtr<Shader> LoadedShader = ShaderLoader::LoadShader(ShaderRegistry::GetShaderMetaData(InShaderHandle));
            Get().m_LoadedShaders[InShaderHandle.GetID()] = std::move(LoadedShader);
        }
    }

    Shader* ShaderManager::GetShader(const ShaderHandle& InShaderHandle)
    {
        return Get().m_LoadedShaders[InShaderHandle.GetID()].get();
    }

    bool ShaderManager::IsLoaded(const ShaderHandle &InShaderHandle)
    {
        return Get().m_LoadedShaders.contains(InShaderHandle.GetID());
    }
}
