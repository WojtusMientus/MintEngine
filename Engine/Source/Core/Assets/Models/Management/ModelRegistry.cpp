
#include "Core/Assets/Models/Management/ModelRegistry.h"
#include "Core/Assets/Models/Management/ModelHandle.h"


namespace Mint::Core
{

    void ModelRegistry::Init()
    {
        RegisterDefaultEngineModels();
        MT_LOG_INFO("Init");
    }

    const ModelMetaData& ModelRegistry::GetModelMetaData(const ModelHandle& InModelHandle)
    {
        CHECK_MESSAGE(Get().m_ModelRegistry.contains(InModelHandle.GetID()), "Cannot Find Model!");
        return Get().m_ModelRegistry[InModelHandle.GetID()];
    }

    TArray<const ModelMetaData*> ModelRegistry::GetAllModelsMetaData()
    {
        TArray<const ModelMetaData*> ModelMetaData;
        ModelMetaData.Reserve(Get().m_ModelRegistry.size());

        for (const auto& Element: Get().m_ModelRegistry)
        {
            ModelMetaData.Add(&Element.second);
        }

        return ModelMetaData;
    }

    void ModelRegistry::RegisterDefaultEngineModels()
    {
        AddModelToRegistry(ModelMetaData::Quad);
        ModelHandle::Quad = ModelHandle::CreateHandleFromMetaData(ModelMetaData::Quad);

        AddModelToRegistry(ModelMetaData::Cube);
        ModelHandle::Cube = ModelHandle::CreateHandleFromMetaData(ModelMetaData::Cube);

        AddModelToRegistry(ModelMetaData::Sphere);
        ModelHandle::Sphere = ModelHandle::CreateHandleFromMetaData(ModelMetaData::Sphere);

        AddModelToRegistry(ModelMetaData::Capsule);
        ModelHandle::Capsule = ModelHandle::CreateHandleFromMetaData(ModelMetaData::Capsule);

        AddModelToRegistry(ModelMetaData::Cylinder);
        ModelHandle::Cylinder = ModelHandle::CreateHandleFromMetaData(ModelMetaData::Cylinder);
    }

    void ModelRegistry::AddModelToRegistry(const ModelMetaData& InModelMetaData)
    {
        auto Success = m_ModelRegistry.try_emplace(InModelMetaData.ID, InModelMetaData);
        ASSERT(Success.second);
    }
}
