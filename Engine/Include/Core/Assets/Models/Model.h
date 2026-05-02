#pragma once

#include "Mesh.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    struct ModelInitData
    {
        TArray<MeshInitData> ModelMeshes;
    };

    class Model
    {
        DEFINE_LOG_CATEGORY(Model)

        public:
            Model() = default;
            ~Model() = default;

            void InitModel(const ModelInitData& InModelInitData);

            NO_DISCARD FORCEINLINE uint32 GetMeshCount() { return m_Meshes.Num(); }
            NO_DISCARD FORCEINLINE uint32 GetMeshCount() const { return m_Meshes.Num(); }

            NO_DISCARD FORCEINLINE const Mesh* GetMeshAt(int32 InIndex) const { return m_Meshes[InIndex].get(); }

        private:

            TArray<TUniquePtr<Mesh>> m_Meshes;
    };
}