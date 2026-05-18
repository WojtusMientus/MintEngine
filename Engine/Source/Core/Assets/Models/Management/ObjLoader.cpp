
#include "Core/Assets/Models/Management/ObjLoader.h"
#include "Core/Assets/Models/Management/ModelMetaData.h"
#include "Core/Assets/Utilities/AssetUtils.h"
#include <fstream>


namespace Mint::Core
{
    TUniquePtr<Model> ObjLoader::LoadModel(const ModelMetaData& InModelToLoad)
    {
        m_LoadedPositions.Empty();
        m_LoadedNormals.Empty();
        m_LoadedTexCoords.Empty();

        ModelInitData InitModelData;
        InitModelData.ModelMeshes.Add(LoadOBJMeshData(InModelToLoad));

        uint32 ModelSizeInBytes = CalculateModelSize(InitModelData);
        float32 ModelSizeInKiloBytes = Math::Round(ModelSizeInBytes / 1024.0f);

        TUniquePtr<Model> LoadedModel = std::make_unique<Model>();
        LoadedModel->InitModel(InitModelData);

        MT_LOG_STATIC(Info, "Model Loaded: Name: {}", InModelToLoad.Name);
        MT_LOG_STATIC(Info, "Model Loaded: Path: {}", InModelToLoad.Path);
        MT_LOG_STATIC(Info, "Model Loaded: Size: {}KB", ModelSizeInKiloBytes);

        return LoadedModel;
    }

    MeshInitData ObjLoader::LoadOBJMeshData(const ModelMetaData& InModelToLoad)
    {
        std::ifstream OBJFileStream(InModelToLoad.Path);

        AssetUtils::HandleAssetLoadFailure( OBJFileStream.is_open(),
            InModelToLoad.LoadContext,
            "Couldn't find OBJ model under path: {}",
            InModelToLoad.Path);

        MeshInitData FinalMeshData;
        String CurrentLine;

        while (std::getline(OBJFileStream, CurrentLine))
        {
            if (CurrentLine.empty() || CurrentLine[0] == '#')
            {
                continue;
            }

            std::stringstream LineStream(CurrentLine);

            String Prefix;
            LineStream >> Prefix;

            if (Prefix == "v")
            {
                HandleNewVertexPosition(LineStream);
            }
            else if (Prefix == "vn")
            {
                HandleNewVertexNormal(LineStream);
            }

            else if (Prefix == "vt")
            {
                HandleNewVertexUV(LineStream);
            }
            else if (Prefix == "f")
            {
                HandleNewFaceVertex(LineStream, FinalMeshData);
            }
        }

        return FinalMeshData;
    }

    void ObjLoader::HandleNewVertexPosition(std::stringstream& InCurrentLine)
    {
        Vector3 Position;
        InCurrentLine >> Position.x >> Position.y >> Position.z;
        m_LoadedPositions.Add(Position);
    }

    void ObjLoader::HandleNewVertexNormal(std::stringstream& InCurrentLine)
    {
        Vector3 Normal;
        InCurrentLine >> Normal.x >> Normal.y >> Normal.z;
        m_LoadedNormals.Add(Normal);
    }

    void ObjLoader::HandleNewVertexUV(std::stringstream& InCurrentLine)
    {
        Vector2 TexCoord;
        InCurrentLine >> TexCoord.x >> TexCoord.y;
        m_LoadedTexCoords.Add(TexCoord);
    }

    void ObjLoader::HandleNewFaceVertex(std::stringstream& InCurrentLine, MeshInitData& InMeshInitData)
    {
        String FirstVertexString;
        String SecondVertexString;
        String ThirdVertexString;

        InCurrentLine >> FirstVertexString >> SecondVertexString >> ThirdVertexString;

        const OBJFaceVertex FirstObjVertex = ConvertLoadedStringVertexToObjVertex(FirstVertexString);
        const OBJFaceVertex SecondObjVertex = ConvertLoadedStringVertexToObjVertex(SecondVertexString);
        const OBJFaceVertex ThirdObjVertex = ConvertLoadedStringVertexToObjVertex(ThirdVertexString);

        AddObjVertexToMeshInitData(FirstObjVertex,  InMeshInitData);
        AddObjVertexToMeshInitData(SecondObjVertex,  InMeshInitData);
        AddObjVertexToMeshInitData(ThirdObjVertex,  InMeshInitData);
    }

    OBJFaceVertex ObjLoader::ConvertLoadedStringVertexToObjVertex(const String& InStringVertex)
    {
        OBJFaceVertex Result;
        std::stringstream StringStream(InStringVertex);

        String PositionPart;
        String TexCoordPart;
        String NormalPart;

        std::getline(StringStream, PositionPart, '/');
        std::getline(StringStream, TexCoordPart, '/');
        std::getline(StringStream, NormalPart, '/');

        Result.PositionIndex = ResolveOBJIndex(PositionPart);
        Result.TexCoordIndex = ResolveOBJIndex(TexCoordPart);
        Result.NormalIndex = ResolveOBJIndex(NormalPart);

        return Result;
    }

    void ObjLoader::AddObjVertexToMeshInitData(const OBJFaceVertex& InOBJFaceVertex, MeshInitData& InMeshInitData)
    {
        Vertex NewVertex;

        NewVertex.Position = m_LoadedPositions[InOBJFaceVertex.PositionIndex];
        NewVertex.Normal = m_LoadedNormals[InOBJFaceVertex.NormalIndex];
        NewVertex.TexCoords = m_LoadedTexCoords[InOBJFaceVertex.TexCoordIndex];

        const uint32 NewVertexIndex = static_cast<uint32>(InMeshInitData.Vertices.Num());

        InMeshInitData.Vertices.Add(NewVertex);
        InMeshInitData.Indices.Add(NewVertexIndex);
    }

    uint32 ObjLoader::CalculateModelSize(const ModelInitData& InModelInitData)
    {
        uint32 FinalModelSizeInBytes = 0;

        for (const MeshInitData& CurrentMeshInitData: InModelInitData.ModelMeshes)
        {
            FinalModelSizeInBytes += CurrentMeshInitData.Vertices.GetDataSizeInBytes();
            FinalModelSizeInBytes += CurrentMeshInitData.Indices.GetDataSizeInBytes();
        }

        return FinalModelSizeInBytes;
    }
}
