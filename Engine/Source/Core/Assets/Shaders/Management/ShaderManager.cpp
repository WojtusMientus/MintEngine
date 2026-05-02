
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

    ShaderHandle ShaderManager::ResolveShaderHandle(const ShaderHandle& InShaderHandle)
    {
        if (!Get().m_LoadedShaders.contains(InShaderHandle.GetID()))
        {
            return ShaderHandle::Default;
        }

        return InShaderHandle;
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
        auto FoundModel = Get().m_LoadedShaders.find(InShaderHandle.GetID());
        CHECK_MESSAGE(FoundModel != Get().m_LoadedShaders.end() && FoundModel->second != nullptr, "Couldn't find Shader!");

        return FoundModel->second.get();
    }

    bool ShaderManager::IsLoaded(const ShaderHandle &InShaderHandle)
    {
        return Get().m_LoadedShaders.contains(InShaderHandle.GetID());
    }
}
