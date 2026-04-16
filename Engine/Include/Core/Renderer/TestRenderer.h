#pragma once

#include "Core/Renderer/Renderer.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Camera;
    class VertexBuffer;
    class Shader;
    class VertexArray;
    class IndexBuffer;

    class TestRenderer: public Renderer
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(TestRenderer)

        public:
            TestRenderer();
            ~TestRenderer() override;

            void Init() override;
            void Update() override;

            void SubmitRender(const TSharedPtr<VertexArray>& InVertexArrayToDraw, const TSharedPtr<Shader>& InShaderToUse) override;

        private:

            TSharedPtr<VertexBuffer> m_VertexBuffer;
            TSharedPtr<IndexBuffer> m_IndexBuffer;
            TSharedPtr<VertexArray> m_VertexArray;

            TSharedPtr<Shader> m_Shader;

            Vector4 m_ClearColor = Vector4(0.1f, 0.1f, 0.1f, 1.0f);

            TSharedPtr<Camera> m_MainCamera;
    };
}