#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "Core/Assets/Models/Management/ModelMetaData.h"


namespace Mint::Core
{
    struct ModelHandle;

    class ModelRegistry: public ISubsystem<ModelRegistry>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(ModelRegistry)

        public:
            ModelRegistry() = default;
            ~ModelRegistry() override = default;

            void Init() override;

            static const ModelMetaData& GetModelMetaData(const ModelHandle& InModelHandle);
            static TArray<const ModelMetaData*> GetAllModelsMetaData();

        private:

            void RegisterDefaultEngineModels();
            void AddModelToRegistry(const ModelMetaData& InModelMetaData);

            TMap<uint32, ModelMetaData> m_ModelRegistry;
    };
}
