#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class Model;
    class Camera;
    class Shader;

    class Renderer: public ISubsystem<Renderer>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(Renderer)

        public:
            Renderer();
            ~Renderer() override;

            void Init() override;
            void PostInit() override;
            void PreUpdate() override;
            void Update() override;
            void Shutdown() override;

            virtual void SubmitRender(const Model* InModelToDraw, Shader* InShaderToUse);
            void SetClearColor(const Vector4& InClearColor);

        private:

            void Clear() const;

            Vector4 m_ClearColor = Vector4(0.1f, 0.1f, 0.1f, 1.0f);
    };
}