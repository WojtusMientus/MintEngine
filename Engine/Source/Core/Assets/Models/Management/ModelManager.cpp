
#include "Core/Assets/Models/Management/ModelManager.h"
#include "Core/Assets/Models/Management/ModelHandle.h"
#include "Core/Assets/Models/Management/ModelLoader.h"
#include "Core/Assets/Models/Management/ModelRegistry.h"


namespace Mint::Core
{
    void ModelManager::PostInit()
    {
        TArray<const ModelMetaData*> ModelMetaDatas = ModelRegistry::GetAllModelsMetaData();

        for (const ModelMetaData* ModelMetaData : ModelMetaDatas)
        {
            if (ModelMetaData->LoadContext == AssetLoadContext::Engine)
            {
                TUniquePtr<Model> LoadedModel = ModelLoader::LoadModel(*ModelMetaData);
                Get().m_LoadedModels[ModelMetaData->ID] = std::move(LoadedModel);
            }
        }
    }

    ModelHandle ModelManager::ResolveModelHandle(const ModelHandle &InModelHandle)
    {
        if (!Get().m_LoadedModels.contains(InModelHandle.GetID()))
        {
            return ModelHandle::Cube;
        }

        return InModelHandle;
    }

    void ModelManager::EnsureModelLoaded(const ModelHandle& InModelHandle)
    {
        if (!IsLoaded(InModelHandle))
        {
            TUniquePtr<Model> LoadedShader = ModelLoader::LoadModel(ModelRegistry::GetModelMetaData(InModelHandle));
            Get().m_LoadedModels[InModelHandle.GetID()] = std::move(LoadedShader);
        }
    }

    Model* ModelManager::GetModel(const ModelHandle& InModelHandle)
    {
        auto FoundModel = Get().m_LoadedModels.find(InModelHandle.GetID());
        CHECK_MESSAGE(FoundModel != Get().m_LoadedModels.end() && FoundModel->second != nullptr, "Couldn't find Model!");

        return FoundModel->second.get();
    }

    bool ModelManager::IsLoaded(const ModelHandle& InModelHandle)
    {
        return Get().m_LoadedModels.contains(InModelHandle.GetID());
    }
}
