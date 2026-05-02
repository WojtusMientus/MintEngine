
#include "Core/Game/Components/MeshComponent.h"
#include "Core/Assets/Models/Management/ModelManager.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Game/Scene/Scene.h"
#include "Core/Renderer/Renderer.h"


namespace Mint::Core
{
    void MeshComponent::Init(GameObject* InGameObject)
    {
        SceneComponent::Init(InGameObject);

        m_Material = std::make_unique<Material>();
        m_Material->Init(ShaderHandle::Default);
        m_ModelHandle = ModelManager::ResolveModelHandle(ModelHandle::Cube);

        Renderer::Get().RegisterMesh(this);
    }

    void MeshComponent::Shutdown()
    {
        Renderer::Get().UnRegisterMesh(this);
        SceneComponent::Shutdown();
    }

    void MeshComponent::UseMaterial()
    {
        if (IsValidRaw(m_Material.get()))
        {
            m_Material->Bind();
        }
    }

    void MeshComponent::SetModelHandle(const ModelHandle& InModelHandle)
    {
        m_ModelHandle = ModelManager::ResolveModelHandle(InModelHandle);
    }

    void MeshComponent::SetShaderHandle(const ShaderHandle& InShaderHandle)
    {
        if (IsValidRaw(m_Material.get()))
        {
            m_Material->SetShaderHandle(InShaderHandle);
        }
    }
}
