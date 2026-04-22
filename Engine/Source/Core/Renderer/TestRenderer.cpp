
#include "Core/Renderer/TestRenderer.h"
#include "Core/Renderer/Vertex.h"
#include "Core/Assets/Shaders/Management/ShaderHandle.h"
#include "Core/Assets/Shaders/Management/ShaderManager.h"
#include "Core/Assets/Textures/Management/TextureHandle.h"
#include "Core/Assets/Textures/Management/TextureManager.h"
#include "Core/Camera/Camera.h"
#include "Core/Assets/Shaders/Shader.h"
#include "Core/Assets/Textures/Texture2D.h"
#include "Core/Assets/Models/Management/ModelHandle.h"
#include "Core/Assets/Models/Management/ModelManager.h"
#include "Core/Renderer/Material/Material.h"
#include "glad/glad.h"


namespace Mint::Core
{
    TestRenderer::TestRenderer()
    {
    }

    TestRenderer::~TestRenderer()
    {
    }

    void TestRenderer::Init()
    {
        Renderer::Init();

        m_MainCamera = std::make_shared<Camera>();
        m_MainCamera->Init();
    }

    void TestRenderer::PostInit()
    {
        m_Shader = ShaderManager::GetShader(ShaderHandle::Default);
        m_TestModel = ModelManager::GetModel(ModelHandle::Capsule);

        m_TestMaterial = std::make_unique<Material>();
        m_TestMaterial->Init(ShaderHandle::Default);
        m_TestMaterial->SetTextureProperty(Names::ShaderProperties::SpecularTextureName, TextureHandle::DefaultSpecular);
    }

    void TestRenderer::Update()
    {
        SubmitRender(m_TestModel, m_Shader);
    }

    void TestRenderer::SubmitRender(const Model* InModelToDraw, Shader* InShaderToUse)
    {
        InShaderToUse->Use();
        InShaderToUse->SetUniformMatrix4f("u_ViewProjectionMat", m_MainCamera->GetViewProjectionMatrix());
        m_TestMaterial->Bind();

        for (int32 Index = 0; Index < m_TestModel->GetMeshCount(); Index++)
        {
            const Mesh* CurrentMesh = m_TestModel->GetMeshAt(Index);
            CurrentMesh->BindMesh();
            glDrawElements(GL_TRIANGLES, CurrentMesh->GetIndexCount(), GL_UNSIGNED_INT, nullptr);
        }
    }
}
