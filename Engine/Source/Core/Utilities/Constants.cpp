
#include "Core/Utilities/Constants.h"

namespace Mint::Core
{
    const char* Paths::Shaders::Lit::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Lit/Vertex.glsl";
    const char* Paths::Shaders::Lit::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Lit/Fragment.glsl";

    const char* Paths::Shaders::Unlit::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Unlit/Vertex.glsl";
    const char* Paths::Shaders::Unlit::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Unlit/Fragment.glsl";

    const char* Paths::Shaders::ScreenQuad::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/ScreenQuad/Vertex.glsl";
    const char* Paths::Shaders::ScreenQuad::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/ScreenQuad/Fragment.glsl";

    const char* Paths::Shaders::Shadow::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Shadow/Vertex.glsl";
    const char* Paths::Shaders::Shadow::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Shadow/Fragment.glsl";

    const char* Paths::Shaders::Debug::Normal::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Debug/Normal/Vertex.glsl";
    const char* Paths::Shaders::Debug::Normal::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Debug/Normal/Fragment.glsl";

    const char* Paths::Shaders::Debug::UV::Vertex = ENGINE_ROOT "/DefaultAssets/Shaders/Debug/UV/Vertex.glsl";
    const char* Paths::Shaders::Debug::UV::Fragment = ENGINE_ROOT "/DefaultAssets/Shaders/Debug/UV/Fragment.glsl";





    const char* Paths::Textures::Default::Albedo = ENGINE_ROOT "/DefaultAssets/Textures/Default/DefaultAlbedo.png";
    const char* Paths::Textures::Default::Specular = ENGINE_ROOT "/DefaultAssets/Textures/Default/DefaultSpecular.png";

    const char* Paths::Textures::Brick::Albedo = ENGINE_ROOT "/DefaultAssets/Textures/Bricks/BrickAlbedo.png";
    const char* Paths::Textures::Brick::Specular = ENGINE_ROOT "/DefaultAssets/Textures/Bricks/BrickSpecular.png";

    const char* Paths::Textures::Stone::Albedo = ENGINE_ROOT "/DefaultAssets/Textures/Stone/StoneAlbedo.png";
    const char* Paths::Textures::Stone::Specular = ENGINE_ROOT "/DefaultAssets/Textures/Stone/StoneSpecular.png";

    const char* Paths::Textures::Crate::Albedo = ENGINE_ROOT "/DefaultAssets/Textures/WoodenCrate/CrateAlbedo.png";
    const char* Paths::Textures::Crate::Specular = ENGINE_ROOT "/DefaultAssets/Textures/WoodenCrate/CrateSpecular.png";

    const char* Paths::Textures::Game::Start = ENGINE_ROOT "/DefaultAssets/Textures/Game/StartImage.png";
    const char* Paths::Textures::Game::Win = ENGINE_ROOT "/DefaultAssets/Textures/Game/WinImage.png";
    const char* Paths::Textures::Game::Lose = ENGINE_ROOT "/DefaultAssets/Textures/Game/LoseImage.png";


    const char* Paths::Models::Quad = ENGINE_ROOT "/DefaultAssets/Models/Default/Quad.obj";
    const char* Paths::Models::Cube = ENGINE_ROOT "/DefaultAssets/Models/Default/Cube.obj";
    const char* Paths::Models::Sphere = ENGINE_ROOT "/DefaultAssets/Models/Default/Sphere.obj";
    const char* Paths::Models::Capsule = ENGINE_ROOT "/DefaultAssets/Models/Default/Capsule.obj";
    const char* Paths::Models::Cylinder = ENGINE_ROOT "/DefaultAssets/Models/Default/Cylinder.obj";


    const char* Paths::Scenes::Default = ENGINE_ROOT "/DefaultAssets/Scenes/DefaultScene.mint";
    const char* Paths::Scenes::Start = ENGINE_ROOT "/DefaultAssets/Scenes/StartScene.mint";
    const char* Paths::Scenes::Win = ENGINE_ROOT "/DefaultAssets/Scenes/WinScene.mint";
    const char* Paths::Scenes::Lose = ENGINE_ROOT "/DefaultAssets/Scenes/LoseScene.mint";


    const char* Names::MaterialProperties::BaseColor = "u_Material.BaseColor";

    const char* Names::MaterialProperties::AlbedoTexture = "u_Material.AlbedoTexture";
    const char* Names::MaterialProperties::SpecularTexture = "u_Material.SpecularTexture";

    const char* Names::MaterialProperties::SpecularPower = "u_Material.SpecularPower";



    const char* Names::ShaderUniformBindings::Object::ModelMatrix = "u_ObjectContext.ModelMatrix";
    const char* Names::ShaderUniformBindings::Object::NormalMatrix = "u_ObjectContext.NormalMatrix";

    const char* Names::ShaderUniformBindings::Scene::ViewProjectionMatrix = "u_SceneContext.ViewProjectionMatrix";
    const char* Names::ShaderUniformBindings::Scene::CameraPosition = "u_SceneContext.CameraPosition";
    const char* Names::ShaderUniformBindings::Scene::RenderTexture = "u_SceneContext.RenderTexture";

    const char* Names::ShaderUniformBindings::Light::DirectionalLight::Direction = "u_DirectionalLightContext.Direction";
    const char* Names::ShaderUniformBindings::Light::DirectionalLight::AmbientColor = "u_DirectionalLightContext.AmbientColor";
    const char* Names::ShaderUniformBindings::Light::DirectionalLight::BaseColor = "u_DirectionalLightContext.BaseColor";


    const char* Names::ShaderUniformBindings::Light::PointLight::ShaderName = "u_PointLightContexts";
    const char* Names::ShaderUniformBindings::Light::PointLight::Count = "u_PointLightCount";

    const char* Names::ShaderUniformBindings::Light::PointLight::Position = "Position";
    const char* Names::ShaderUniformBindings::Light::PointLight::BaseColor = "BaseColor";
    const char* Names::ShaderUniformBindings::Light::PointLight::Radius = "Radius";


    const char* Names::ShaderUniformBindings::Shadow::MainLightShadow::HasShadowMap = "u_MainLightShadowContext.HasShadowMap";
    const char* Names::ShaderUniformBindings::Shadow::MainLightShadow::LightViewProjectionMatrix = "u_MainLightShadowContext.LightViewProjectionMatrix";
    const char* Names::ShaderUniformBindings::Shadow::MainLightShadow::Bias = "u_MainLightShadowContext.Bias";

    const char* Names::ShaderUniformBindings::Shadow::MainLightShadow::RadiusPCF = "u_MainLightShadowContext.RadiusPCF";
    const char* Names::ShaderUniformBindings::Shadow::MainLightShadow::RadiusSquared = "u_MainLightShadowContext.RadiusSquared";

    const char* Names::ShaderUniformBindings::Shadow::MainLightShadow::ShadowMapTexture = "u_MainLightShadowContext.ShadowMapTexture";


    const char* Names::ShaderUniformBindings::Frame::MainColorMapTexture = "u_FrameContext.ColorMapTexture";

}
