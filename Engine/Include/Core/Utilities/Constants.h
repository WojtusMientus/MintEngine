#pragma once

#include "Core/Aliases/Types.h"
#include "Core/Utilities/CoreMacros.h"

namespace Mint::Core
{
    struct Paths
    {
        struct Shaders
        {
            struct Lit
            {
                static const char* Vertex;
                static const char* Fragment;
            };

            struct Unlit
            {
                static const char* Vertex;
                static const char* Fragment;
            };

            struct ScreenQuad
            {
                static const char* Vertex;
                static const char* Fragment;
            };

            struct Shadow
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
            struct Default
            {
                static const char* Albedo;
                static const char* Specular;
            };

            struct Brick
            {
                static const char* Albedo;
                static const char* Specular;
            };

            struct Stone
            {
                static const char* Albedo;
                static const char* Specular;
            };

            struct Crate
            {
                static const char* Albedo;
                static const char* Specular;
            };

            struct Game
            {
                static const char* Start;
                static const char* Win;
                static const char* Lose;
            };
        };

        struct Models
        {
            static const char* Quad;
            static const char* Cube;
            static const char* Sphere;
            static const char* Capsule;
            static const char* Cylinder;
        };

        struct Scenes
        {
            static const char* Default;
            static const char* Start;
            static const char* Win;
            static const char* Lose;
        };

    };

    struct Names
    {
        struct MaterialProperties
        {
            static const char* BaseColor;

            static const char* AlbedoTexture;
            static const char* SpecularTexture;

            static const char* SpecularPower;
        };

        struct ShaderUniformBindings
        {
            struct Object
            {
                static const char* ModelMatrix;
                static const char* NormalMatrix;
            };

            struct Scene
            {
                static const char* ViewProjectionMatrix;
                static const char* CameraPosition;
                static const char* RenderTexture;
            };

            struct Light
            {

                struct DirectionalLight
                {
                    static const char* Direction;
                    static const char* AmbientColor;
                    static const char* BaseColor;
                };

                struct PointLight
                {
                    static const char* ShaderName;
                    static const char* Count;

                    static const char* Position;
                    static const char* BaseColor;
                    static const char* Radius;
                };
            };

            struct Shadow
            {
                struct MainLightShadow
                {
                    static const char* HasShadowMap;

                    static const char* LightViewProjectionMatrix;
                    static const char* Bias;
                    static const char* RadiusPCF;
                    static const char* RadiusSquared;
                    static const char* ShadowMapTexture;
                };
            };

            struct Frame
            {
                static const char* MainColorMapTexture;
            };

        };
    };


    struct TextureSlots
    {
        inline static int32 MainColorMapSlot = 0;
        inline static int32 MainLightShadowMapSlot = 2;
    };

}



