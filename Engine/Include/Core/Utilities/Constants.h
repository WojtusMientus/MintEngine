#pragma once

#include "Core/Utilities/CoreMacros.h"

namespace Mint::Core
{
    struct Paths
    {
        struct Shaders
        {
            struct Default
            {
                static const char* Vertex;
                static const char* Fragment;
            };

            struct Unlit
            {
                static const char* Vertex;
                static const char* Fragment;
            };

            struct Debug
            {
                struct Normal
                {
                    static const char* Vertex;
                    static const char* Fragment;
                };

                struct UV
                {
                    static const char* Vertex;
                    static const char* Fragment;
                };
            };
        };

        struct Textures
        {
            static const char* Albedo;
            static const char* Specular;
        };

        struct Models
        {
            static const char* Quad;
            static const char* Cube;
            static const char* Sphere;
            static const char* Capsule;
            static const char* Cylinder;
        };

    };

    struct Names
    {
        struct ShaderProperties
        {
            static const char* BaseColor;

            static const char* DiffuseTextureName;
            static const char* SpecularTextureName;

            static const char* WorldMatrix;
            static const char* ViewProjectionMatrix;
        };
    };

}



