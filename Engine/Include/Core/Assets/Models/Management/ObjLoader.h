#pragma once

#include "Core/Assets/Models/Model.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct ModelMetaData;


    struct OBJFaceVertex
    {
        int32 PositionIndex = -1;
        int32 TexCoordIndex = -1;
        int32 NormalIndex = -1;
    };


    class ObjLoader
    {
        DEFINE_STATIC_LOG_CATEGORY(ObjlLoader)

        public:
            ObjLoader() = default;
            ~ObjLoader() = default;


            static TUniquePtr<Model> LoadModel(const ModelMetaData& InModelToLoad);

        private:

            static MeshInitData LoadOBJMeshData(const ModelMetaData& InModelToLoad);

            static void HandleNewVertexPosition(std::stringstream& InCurrentLine);
            static void HandleNewVertexNormal(std::stringstream& InCurrentLine);
            static void HandleNewVertexUV(std::stringstream& InCurrentLine);
            static void HandleNewFaceVertex(std::stringstream& InCurrentLine, MeshInitData& InMeshInitData);

            static OBJFaceVertex ConvertLoadedStringVertexToObjVertex(const String& InStringVertex);
            FORCEINLINE static int32 ResolveOBJIndex(const String& InStringIndex)
                { return Math::ToInt(InStringIndex) - 1; }

            static void AddObjVertexToMeshInitData(const OBJFaceVertex& InOBJFaceVertex, MeshInitData& InMeshInitData);

            static uint32 CalculateModelSize(const ModelInitData& InModelInitData);


            inline static TArray<Vector3> m_LoadedPositions;
            inline static TArray<Vector2> m_LoadedTexCoords;
            inline static TArray<Vector3> m_LoadedNormals;
    };
}