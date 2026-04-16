
#include "Core/Renderer/Renderer.h"
#include "Core/Window.h"
#include "Core/Renderer/Shader.h"
#include "Core/Renderer/VertexArray.h"
#include "glad/glad.h"


namespace Mint::Core
{
    Renderer::Renderer()
    {
    }

    Renderer::~Renderer()
    {
    }

    void Renderer::Init()
    {
    }

    void Renderer::PostInit()
    {
    }

    void Renderer::PreUpdate()
    {
        Clear();
    }

    void Renderer::Update()
    {
    }

    void Renderer::Shutdown()
    {
    }

    void Renderer::SubmitRender(const TSharedPtr<VertexArray>& InVertexArrayToDraw,
        const TSharedPtr<Shader>& InShaderToUse)
    {
    }

    void Renderer::SetClearColor(const Vector4 &InClearColor)
    {
        m_ClearColor = InClearColor;
    }

    void Renderer::Clear() const
    {
        glClearColor(m_ClearColor.r, m_ClearColor.g, m_ClearColor.b, m_ClearColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
}
