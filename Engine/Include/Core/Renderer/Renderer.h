#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"
#include "RenderContext/RenderContext.h"


namespace Mint::Core
{
    class ShadowRenderPass;
    class FinalRenderPass;
    class SceneRenderPass;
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
            void Update(float32 InDeltaTime) override;
            void Shutdown() override;

            void SetClearColor(const Vector4& InClearColor);

            void ClearColor();
            void ClearDepth();
            void ClearStencil();
            void ClearColorDepthStencil();

            void EnableDepthTest();
            void DisableDepthTest();

            void EnableStencilTest();
            void DisableStencilTest();

            void EnableCulling();
            void DisableCulling();

            void CullFrontFace();
            void CullBackFace();

            void RenderScene();
            void RenderSceneDepth(const Shader* InDepthShader);

            void BindDefaultFrameBuffer();

            void SetRenderTargetSize(int32 InWidth, int32 InHeight);

            void RegisterMesh(MeshComponent* InMeshComponent);
            void UnRegisterMesh(const MeshComponent* InMeshComponent);

            NO_DISCARD FORCEINLINE const RenderContext& GetRenderContext() const { return m_RenderContext; }

        private:

            void ResetRenderContext();
            void UpdateSceneContext();
            void UpdateLightContext();

            NO_DISCARD ObjectContext CreateObjectContext(const MeshComponent& InMeshComponent) const;

            RenderContext m_RenderContext;

            TUniquePtr<ShadowRenderPass> m_ShadowRenderPass;
            TUniquePtr<SceneRenderPass> m_SceneRenderPass;
            TUniquePtr<FinalRenderPass> m_FinalRenderPass;

            Vector4 m_ClearColor = Vector4(0.1f, 0.1f, 0.1f, 1.0f);
            TArray<TWeakObjectPtr<MeshComponent>> m_WeakSceneMeshes;
    };
}
