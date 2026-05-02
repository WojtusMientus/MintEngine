#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class MeshComponent;
    class Material;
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
            void Update(float32 InDeltaTime) override;
            void Shutdown() override;

            void SetClearColor(const Vector4& InClearColor);

            void RegisterMesh(MeshComponent* InMeshComponent);
            void UnRegisterMesh(const MeshComponent* InMeshComponent);

        private:

            void Clear() const;

            void RenderSubmittedSceneMeshes() const;


            Vector4 m_ClearColor = Vector4(0.1f, 0.1f, 0.1f, 1.0f);
            TArray<TWeakObjectPtr<MeshComponent>> m_WeakSceneMeshes;
    };
}