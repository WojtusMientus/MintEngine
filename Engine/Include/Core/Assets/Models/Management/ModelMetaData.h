#pragma once

#include "Core/Assets/Utilities/AssetEnums.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct ModelMetaData
    {
        uint32 ID;
        String Name;
        String Path;
        AssetLoadContext LoadContext = AssetLoadContext::Runtime;

        static ModelMetaData Quad;
        static ModelMetaData Cube;
        static ModelMetaData Sphere;
        static ModelMetaData Capsule;
        static ModelMetaData Cylinder;
    };

    inline ModelMetaData ModelMetaData::Quad = {

        1,
        "Quad",
        Paths::Models::Quad,
        AssetLoadContext::Engine
    };

    inline ModelMetaData ModelMetaData::Cube = {

        2,
        "Cube",
        Paths::Models::Cube,
        AssetLoadContext::Engine
    };

    inline ModelMetaData ModelMetaData::Sphere = {

        3,
        "Sphere",
        Paths::Models::Sphere,
        AssetLoadContext::Engine
    };

    inline ModelMetaData ModelMetaData::Capsule = {

        4,
        "Capsule",
        Paths::Models::Capsule,
        AssetLoadContext::Engine
    };

    inline ModelMetaData ModelMetaData::Cylinder = {

        5,
        "Cylinder",
        Paths::Models::Cylinder,
        AssetLoadContext::Engine
    };

}
