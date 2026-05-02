#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "Core/Assets/Models/Model.h"


namespace Mint::Core
{
    struct ModelMetaData;
    struct ModelHandle;

    class ModelManager: public ISubsystem<ModelManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(ModelManager)

        public:
            ModelManager() = default;
            ~ModelManager() override {}

            void PostInit() override;

            static ModelHandle ResolveModelHandle(const ModelHandle& InModelHandle);
            static void EnsureModelLoaded(const ModelHandle& InModelHandle);
            static Model* GetModel(const ModelHandle& InModelHandle);

            NO_DISCARD static bool IsLoaded(const ModelHandle& InModelHandle);

        private:

            TMap<uint32, TUniquePtr<Model>> m_LoadedModels;
    };
}