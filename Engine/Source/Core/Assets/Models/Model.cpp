
#include "Core/Assets/Models/Model.h"


namespace Mint::Core
{
    void Model::InitModel(const ModelInitData& InModelInitData)
    {
        for (const MeshInitData& CurrentMeshData: InModelInitData.ModelMeshes)
        {
            m_Meshes.EmplaceBack(std::make_unique<Mesh>());
            m_Meshes.Back()->InitMesh(CurrentMeshData);
        }
    }


}
