#pragma once

#include "Core/Utilities/Core.h"
#include "Core/Assets/Models/Model.h"
#include <assimp/scene.h>

#include "Core/Assets/Utilities/AssetUtils.h"


namespace Mint::Core
{
    struct ModelMetaData;

    class ModelLoader
    {
        DEFINE_STATIC_LOG_CATEGORY(ModelLoader)

        public:
            ModelLoader() = default;
            ~ModelLoader() = default;

            static TUniquePtr<Model> LoadModel(const ModelMetaData& InModelToLoad);

        private:

            static void ProcessNode(aiNode* InNode, const aiScene* InScene, ModelInitData& InModelInitData);
            static MeshInitData CreateMeshInitData(aiMesh* InMesh, const aiScene* InScene);

            static TArray<Vertex> CreateVertexData(aiMesh* InMesh, const aiScene* InScene);
            static TArray<uint32> CreateIndexData(aiMesh* InMesh, const aiScene* InScene);

    };
}
