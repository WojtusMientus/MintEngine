#pragma once

#include "Core/Renderer/Renderer.h"
#include "Core/Renderer/Material/Material.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Material;
    class Model;
    class Texture;
    class Texture2D;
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
            void PostInit() override;
            void Update() override;

            void SubmitRender(const Model* InModelToDraw, Shader* InShaderToUse) override;

        private:

            Shader* m_Shader;
            Model* m_TestModel;
            TUniquePtr<Material> m_TestMaterial;

            Vector4 m_ClearColor = Vector4(0.1f, 0.1f, 0.1f, 1.0f);

            TSharedPtr<Camera> m_MainCamera;
    };
}