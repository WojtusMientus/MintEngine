#include "Core/Assets/Models/Management/ModelLoader.h"
#include "Core/Assets/Models/Management/ModelMetaData.h"
#include <assimp/Importer.hpp>
#include "assimp/postprocess.h"
#include "Core/Assets/Utilities/AssetUtils.h"


namespace Mint::Core
{
    TUniquePtr<Model> ModelLoader::LoadModel(const ModelMetaData& InModelToLoad)
    {
        Assimp::Importer AssimpImporter;
        const aiScene *AssimpScene = AssimpImporter.ReadFile(InModelToLoad.Path,
        aiProcess_Triangulate);

        AssetUtils::HandleAssetLoadFailure(AssimpScene && AssimpScene->mRootNode,
            InModelToLoad.LoadContext, "Couldn't find model under path: {}. Error Code: {}",
            InModelToLoad.Path, AssimpImporter.GetErrorString());

        ModelInitData InitModelData;
        ProcessNode(AssimpScene->mRootNode, AssimpScene, InitModelData);

        TUniquePtr<Model> LoadedModel = std::make_unique<Model>();
        LoadedModel->InitModel(InitModelData);

        MT_LOG_STATIC(Info, "Model Loaded: {}, {}", InModelToLoad.Name, InModelToLoad.Path);
        return LoadedModel;
    }

    void ModelLoader::ProcessNode(aiNode *InNode, const aiScene *InScene, ModelInitData &InModelInitData)
    {
        for (int i = 0; i < InNode->mNumMeshes; i++)
        {
            aiMesh *AssimpMesh = InScene->mMeshes[InNode->mMeshes[i]];
            InModelInitData.ModelMeshes.Add(CreateMeshInitData(AssimpMesh, InScene));
        }

        for (int i = 0; i < InNode->mNumChildren; i++)
        {
            ProcessNode(InNode->mChildren[i], InScene, InModelInitData);
        }
    }

    MeshInitData ModelLoader::CreateMeshInitData(aiMesh *InMesh, const aiScene *InScene)
    {
        MeshInitData CurrentMeshInitData;
        CurrentMeshInitData.Vertices = CreateVertexData(InMesh, InScene);
        CurrentMeshInitData.Indices = CreateIndexData(InMesh, InScene);

        return CurrentMeshInitData;
    }

    TArray<Vertex> ModelLoader::CreateVertexData(aiMesh *InMesh, const aiScene *InScene)
    {
        TArray<Vertex> VertexData;
        VertexData.Reserve(InMesh->mNumVertices);

        for (int i = 0; i < InMesh->mNumVertices; i++)
        {
            Vertex NewVertex;

            NewVertex.Position.x = InMesh->mVertices[i].x;
            NewVertex.Position.y = InMesh->mVertices[i].y;
            NewVertex.Position.z = InMesh->mVertices[i].z;

            NewVertex.Normal.x = InMesh->mNormals[i].x;
            NewVertex.Normal.y = InMesh->mNormals[i].y;
            NewVertex.Normal.z = InMesh->mNormals[i].z;

            if (InMesh->mTextureCoords[0])
            {
                NewVertex.TexCoords.x = InMesh->mTextureCoords[0][i].x;
                NewVertex.TexCoords.y = InMesh->mTextureCoords[0][i].y;
            }
            else
            {
                NewVertex.TexCoords = Vector2(0.0f);
            }

            VertexData.Add(NewVertex);
        }

        return VertexData;
    }

    TArray<uint32> ModelLoader::CreateIndexData(aiMesh *InMesh, const aiScene *InScene)
    {
        TArray<uint32> IndexData;
        IndexData.Reserve(InMesh->mNumFaces);

        for (int i = 0; i < InMesh->mNumFaces; i++)
        {
            aiFace AssimpFace = InMesh->mFaces[i];

            for (int i = 0; i < AssimpFace.mNumIndices; i++)
            {
                IndexData.Add(AssimpFace.mIndices[i]);
            }
        }

        return IndexData;
    }


    // TUniquePtr<Shader> ShaderLoader::LoadShader(const ShaderMetaData& InShaderToLoad)
    // {
    //     String VertexShaderCode = LoadShaderCodeFromPath(InShaderToLoad.VertexPath);
    //     String FragmentShaderCode = LoadShaderCodeFromPath(InShaderToLoad.FragmentPath);
    //
    //     return std::make_unique<Shader>(VertexShaderCode, FragmentShaderCode);
    // }
    //
    // String ShaderLoader::LoadShaderCodeFromPath(const String& InShaderPath)
    // {
    //     std::ifstream ShaderFileStream;
    //     std::stringstream ShaderStream;
    //
    //     ShaderFileStream.open(InShaderPath);
    //     CHECK_MESSAGE(ShaderFileStream.is_open(), "Couldn't find shader under path: {}", InShaderPath);
    //
    //     ShaderStream << ShaderFileStream.rdbuf();
    //     ShaderFileStream.close();
    //
    //     return ShaderStream.str();
    // }
}
