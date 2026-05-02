
#include "Core/Renderer/Renderer.h"
#include "Core/Window.h"
#include "Core/Camera/CameraManager.h"
#include "Core/Game/Object/ObjectUtils.h"
#include "Core/Game/Components/MeshComponent.h"
#include "Core/Utilities/ArrayUtils.h"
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
        glEnable(GL_DEPTH_TEST);
    }

    void Renderer::PostInit()
    {
    }

    void Renderer::PreUpdate()
    {
        Clear();
    }

    void Renderer::Update(float32 InDeltaTime)
    {
        RenderSubmittedSceneMeshes();
    }

    void Renderer::Shutdown()
    {
    }

    void Renderer::SetClearColor(const Vector4 &InClearColor)
    {
        m_ClearColor = InClearColor;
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

    void Renderer::Clear() const
    {
        glClearColor(m_ClearColor.r, m_ClearColor.g, m_ClearColor.b, m_ClearColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::RenderSubmittedSceneMeshes() const
    {
        Matrix4 CameraViewProjectionMatrix = CameraManager::Get().GetViewProjectionMatrix();

        for (const TWeakObjectPtr<MeshComponent>& CurrentMeshComponent : m_WeakSceneMeshes)
        {
            if (!CurrentMeshComponent.IsValid())
            {
                continue;
            }

            CurrentMeshComponent.Get()->UseMaterial();

            CurrentMeshComponent.Get()->GetMaterial()->GetUsedShader()->SetUniformMatrix4f(Names::ShaderProperties::ViewProjectionMatrix, CameraViewProjectionMatrix);
            CurrentMeshComponent.Get()->GetMaterial()->GetUsedShader()->SetUniformMatrix4f(Names::ShaderProperties::WorldMatrix, CurrentMeshComponent.Get()->GetWorldMatrix());

            for (int32 Index = 0; Index <  CurrentMeshComponent.Get()->GetModel()->GetMeshCount(); Index++)
            {
                const Mesh* CurrentMesh = CurrentMeshComponent.Get()->GetModel()->GetMeshAt(Index);
                CurrentMesh->BindMesh();
                glDrawElements(GL_TRIANGLES, CurrentMesh->GetIndexCount(), GL_UNSIGNED_INT, nullptr);
            }
        }
    }
}
