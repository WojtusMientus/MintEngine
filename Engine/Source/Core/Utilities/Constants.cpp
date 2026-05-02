
#include "Core/Utilities/Constants.h"

namespace Mint::Core
{
    const char* Paths::Shaders::Default::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Default/Vertex.glsl";
    const char* Paths::Shaders::Default::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Default/Fragment.glsl";

    const char* Paths::Shaders::Unlit::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Unlit/Vertex.glsl";
    const char* Paths::Shaders::Unlit::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Unlit/Fragment.glsl";

    const char* Paths::Shaders::Debug::Normal::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Debug/Normal/Vertex.glsl";
    const char* Paths::Shaders::Debug::Normal::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Debug/Normal/Fragment.glsl";

    const char* Paths::Shaders::Debug::UV::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Debug/UV/Vertex.glsl";
    const char* Paths::Shaders::Debug::UV::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Debug/UV/Fragment.glsl";

    const char* Paths::Textures::Albedo = ENGINE_ROOT "/DefaultAssets/Textures/Default/Albedo.png";
    const char* Paths::Textures::Specular = ENGINE_ROOT "/DefaultAssets/Textures/Default/Specular.png";

    const char* Paths::Models::Quad = ENGINE_ROOT "/DefaultAssets/Models/Default/Quad.obj";
    const char* Paths::Models::Cube = ENGINE_ROOT "/DefaultAssets/Models/Default/Cube.obj";
    const char* Paths::Models::Sphere = ENGINE_ROOT "/DefaultAssets/Models/Default/Sphere.obj";
    const char* Paths::Models::Capsule = ENGINE_ROOT "/DefaultAssets/Models/Default/Capsule.obj";
    const char* Paths::Models::Cylinder = ENGINE_ROOT "/DefaultAssets/Models/Default/Cylinder.obj";


    const char* Names::ShaderProperties::BaseColor = "BaseColor";

    const char* Names::ShaderProperties::DiffuseTextureName = "DiffuseTexture";
    const char* Names::ShaderProperties::SpecularTextureName = "SpecularTexture";

    const char* Names::ShaderProperties::WorldMatrix = "u_ModelMatrix";
    const char* Names::ShaderProperties::ViewProjectionMatrix = "u_ViewProjectionMatrix";

}
