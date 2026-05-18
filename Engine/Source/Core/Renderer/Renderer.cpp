
#include "Core/Renderer/Renderer.h"
#include "Core/Window.h"
#include "Core/Assets/Shaders/Management/ShaderRegistry.h"
#include "Core/Camera/CameraManager.h"
#include "Core/Engine/MintEngine.h"
#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Game/Components/MeshComponent.h"
#include "Core/Renderer/Light/LightManager.h"
#include "Core/Renderer/RenderPasses/FinalRenderPass.h"
#include "Core/Renderer/RenderPasses/SceneRenderPass.h"
#include "Core/Renderer/RenderPasses/ShadowRenderPass.h"
#include "Core/Utilities/ArrayUtils.h"
#include "glad/glad.h"


namespace Mint::Core
{
    Renderer::Renderer() {}
    Renderer::~Renderer() {}

    void Renderer::Init()
    {
        EnableDepthTest();
        EnableStencilTest();
        EnableCulling();

        m_ShadowRenderPass = std::make_unique<ShadowRenderPass>();
        m_SceneRenderPass = std::make_unique<SceneRenderPass>();
        // m_FinalRenderPass = std::make_unique<FinalRenderPass>();
    }

    void Renderer::PostInit()
    {
        const Window& MainWindow = MintEngine::Get().GetWindow();

        int32 InitialWidth = MainWindow.GetWindowWidth();
        int32 InitialHeight = MainWindow.GetWindowHeight();

        m_ShadowRenderPass->Init(InitialWidth, InitialHeight);
        m_SceneRenderPass->Init(InitialWidth, InitialHeight);
        // m_FinalRenderPass->Init(ViewportWidth, VieportHeight);
    }

    void Renderer::Update(float32 InDeltaTime)
    {
        ResetRenderContext();
        UpdateSceneContext();
        UpdateLightContext();

        if (IsValidRaw(m_ShadowRenderPass.get()))
        {
            m_ShadowRenderPass->ExecutePass(m_RenderContext);
        }
        if (IsValidRaw(m_SceneRenderPass.get()))
        {
            m_SceneRenderPass->ExecutePass(m_RenderContext);
        }
        // if (IsValidRaw(m_FinalRenderPass.get()))
        // {
        //     m_FinalRenderPass->ExecutePass();
        // }
    }

    void Renderer::Shutdown()
    {
    }

    void Renderer::SetClearColor(const Vector4 &InClearColor)
    {
        m_ClearColor = InClearColor;
    }

    void Renderer::ClearColor()
    {
        glClearColor(m_ClearColor.r, m_ClearColor.g, m_ClearColor.b, m_ClearColor.a);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void Renderer::ClearDepth()
    {
        glClear(GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::ClearStencil()
    {
        glClear(GL_STENCIL_BUFFER_BIT);
    }

    void Renderer::ClearColorDepthStencil()
    {
        glClearColor(m_ClearColor.r, m_ClearColor.g, m_ClearColor.b, m_ClearColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    }

    void Renderer::EnableDepthTest()
    {
        glEnable(GL_DEPTH_TEST);
    }

    void Renderer::DisableDepthTest()
    {
        glDisable(GL_DEPTH_TEST);
    }

    void Renderer::EnableStencilTest()
    {
        glEnable(GL_STENCIL_TEST);
    }

    void Renderer::DisableStencilTest()
    {
        glDisable(GL_STENCIL_TEST);
    }

    void Renderer::EnableCulling()
    {
        glEnable(GL_CULL_FACE);
    }

    void Renderer::DisableCulling()
    {
        glDisable(GL_CULL_FACE);
    }

    void Renderer::CullFrontFace()
    {
        glCullFace(GL_FRONT);
    }

    void Renderer::CullBackFace()
    {
        glCullFace(GL_BACK);
    }

    void Renderer::RenderScene()
    {
        for (const TWeakObjectPtr<MeshComponent>& CurrentMeshComponent : m_WeakSceneMeshes)
        {
            if (!CurrentMeshComponent.IsValid())
            {
                continue;
            }

            MeshComponent* ResolvedMesh = CurrentMeshComponent.Get();
            m_RenderContext.ObjectContext = CreateObjectContext(*ResolvedMesh);

            const Shader* ResolvedShader = ShaderManager::GetShader(CurrentMeshComponent.Get()->GetMaterial()->GetShaderHandle());

            ResolvedShader->Use();
            ResolvedMesh->BindMaterial(ResolvedShader);

            ResolvedShader->UploadUniforms(m_RenderContext);

            for (int32 Index = 0; Index <  ResolvedMesh->GetModel()->GetMeshCount(); Index++)
            {
                const Mesh* CurrentMesh = ResolvedMesh->GetModel()->GetMeshAt(Index);

                if (!IsValidRaw(CurrentMesh))
                {
                    continue;
                }

                CurrentMesh->BindMesh();
                glDrawElements(GL_TRIANGLES, CurrentMesh->GetIndexCount(), GL_UNSIGNED_INT, nullptr);
            }
        }
    }

    void Renderer::RenderSceneDepth(const Shader* InDepthShader)
    {
        if (!IsValidRaw(InDepthShader))
        {
            return;
        }

        InDepthShader->Use();

        for (const TWeakObjectPtr<MeshComponent>& CurrentMeshComponent : m_WeakSceneMeshes)
        {
            if (!CurrentMeshComponent.IsValid() || !CurrentMeshComponent.Get()->CanCastShadows())
            {
                continue;
            }

            MeshComponent* ResolvedMesh = CurrentMeshComponent.Get();
            m_RenderContext.ObjectContext = CreateObjectContext(*ResolvedMesh);

            InDepthShader->UploadUniforms(m_RenderContext);

            for (int32 Index = 0; Index <  ResolvedMesh->GetModel()->GetMeshCount(); Index++)
            {
                const Mesh* CurrentMesh = ResolvedMesh->GetModel()->GetMeshAt(Index);

                if (!IsValidRaw(CurrentMesh))
                {
                    continue;
                }

                CurrentMesh->BindMesh();
                glDrawElements(GL_TRIANGLES, CurrentMesh->GetIndexCount(), GL_UNSIGNED_INT, nullptr);
            }
        }
    }

    void Renderer::BindDefaultFrameBuffer()
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void Renderer::SetRenderTargetSize(int32 InWidth, int32 InHeight)
    {
        if (IsValidRaw(m_SceneRenderPass.get()))
        {
            m_SceneRenderPass->Resize(InWidth, InHeight);
        }
        if (IsValidRaw(m_FinalRenderPass.get()))
        {
            m_FinalRenderPass->Resize(InWidth, InHeight);
        }
    }

    void Renderer::RegisterMesh(MeshComponent* InMeshComponent)
    {
        if (!IsValidRaw(InMeshComponent))
        {
            return;
        }

        m_WeakSceneMeshes.Add(TWeakObjectPtr<MeshComponent>(InMeshComponent));
    }

    void Renderer::UnRegisterMesh(const MeshComponent* InMeshComponent)
    {
        if (!IsValidRaw(InMeshComponent))
        {
            return;
        }

        const int32 ComponentIndex = ArrayUtils::FindWeakObjectIndex(m_WeakSceneMeshes, InMeshComponent);
        if (ComponentIndex != INVALID_INDEX)
        {
            m_WeakSceneMeshes.RemoveAt(ComponentIndex);
        }
    }

    void Renderer::ResetRenderContext()
    {
        m_RenderContext = RenderContext();
    }

    void Renderer::UpdateSceneContext()
    {
        CameraManager::Get().UpdateSceneContext();
        m_RenderContext.SceneContext = CameraManager::Get().GetSceneContext();
    }

    void Renderer::UpdateLightContext()
    {
        LightManager::Get().UpdateLightContext();
        m_RenderContext.LightContext = LightManager::Get().GetLightContext();
    }

    ObjectContext Renderer::CreateObjectContext(const MeshComponent& InMeshComponent) const
    {
        ObjectContext CreatedObjectContext;
        CreatedObjectContext.ModelMat = InMeshComponent.GetWorldMatrix();
        CreatedObjectContext.NormalMat = InMeshComponent.GetNormalMatrix();
        return CreatedObjectContext;
    }
}
