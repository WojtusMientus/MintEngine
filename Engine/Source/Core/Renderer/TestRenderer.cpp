
#include "Core/Renderer/TestRenderer.h"
#include "Core/Camera/Camera.h"
#include "Core/Renderer/IndexBuffer.h"
#include "Core/Renderer/Shader.h"
#include "Core/Renderer/VertexArray.h"
#include "Core/Renderer/VertexBuffer.h"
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
        m_MainCamera = std::make_shared<Camera>();
        m_MainCamera->Init();

        m_VertexArray = std::make_shared<VertexArray>();
        m_VertexBuffer = std::make_shared<VertexBuffer>();
        m_IndexBuffer = std::make_shared<IndexBuffer>();

        TArray<float32> VertexPositions = {
            -0.5f, -0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            0.5f,  0.5f, 0.0f,
            -0.5f,  0.5f, 0.0f,
        };

        TArray<uint32> VertexIndices = {
            0, 1, 2,
            0, 2, 3,
        };

        m_VertexArray->InitBuffer();
        m_VertexBuffer->InitBuffer(&VertexPositions[0], VertexPositions.Num());
        m_IndexBuffer->InitBuffer(&VertexIndices[0], VertexIndices.Num());

        m_VertexArray->BindBuffers(m_VertexBuffer, m_IndexBuffer);

        std::string FragmentShaderSource = std::string(ENGINE_ROOT) + "/DefaultAssets/Shaders/BaseFragmentShader.frag";
        std::string VertexShaderSource = std::string(ENGINE_ROOT) + "/DefaultAssets/Shaders/BaseVertexShader.vert";

        m_Shader = std::make_shared<Shader>();
        m_Shader->InitShader(VertexShaderSource.c_str(), FragmentShaderSource.c_str());
    }

    void TestRenderer::Update()
    {
        SubmitRender(m_VertexArray, m_Shader);
    }

    void TestRenderer::SubmitRender(const TSharedPtr<VertexArray>& InVertexArrayToDraw,
        const TSharedPtr<Shader>& InShaderToUse)
    {
        InVertexArrayToDraw->Bind();
        InShaderToUse->Use();
        InShaderToUse->SetUniformMatrix4f("u_ViewProjectionMat", m_MainCamera->GetViewProjectionMatrix());
        glDrawElements(GL_TRIANGLES, InVertexArrayToDraw->GetIndexCount(), GL_UNSIGNED_INT, nullptr);
    }
}
