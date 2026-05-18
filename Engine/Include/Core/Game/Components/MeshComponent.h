#pragma once

#include "SceneComponent.h"
#include "Core/Assets/Models/Model.h"
#include "Core/Assets/Models/Management/ModelHandle.h"
#include "Core/Assets/Models/Management/ModelManager.h"
#include "Core/Renderer/Material/Material.h"
#include "Core/Assets/Shaders/Management/ShaderHandle.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class MeshComponent: public SceneComponent
    {
        DECLARE_COMPONENT(MeshComponent);

        public:
            MeshComponent() = default;
            ~MeshComponent() override = default;

            void Init(GameObject* InGameObject) override;
            void Shutdown() override;

            void BindMaterial(const Shader* InShader);


            NO_DISCARD FORCEINLINE ModelHandle GetModelHandle() const
                { return m_ModelHandle; }

            NO_DISCARD FORCEINLINE Model* GetModel()
                { return ModelManager::GetModel(m_ModelHandle); }
            NO_DISCARD FORCEINLINE const Model* GetModel() const
                { return ModelManager::GetModel(m_ModelHandle); }

            NO_DISCARD FORCEINLINE bool CanCastShadows() const { return m_CanCastShadows; }

            NO_DISCARD FORCEINLINE Material* GetMaterial()
                { CHECK(m_Material.get() != nullptr); return m_Material.get(); }
            NO_DISCARD FORCEINLINE const Material* GetMaterial() const
                { CHECK(m_Material.get() != nullptr); return m_Material.get(); }


            void SetModelHandle(const ModelHandle& InModelHandle);
            void SetCastShadowsEnabled(bool InCastShadowsEnabled);
            void SetShaderHandle(const ShaderHandle& InShaderHandle);

        private:

            ModelHandle m_ModelHandle = ModelHandle::Cube;
            bool m_CanCastShadows = true;

            TUniquePtr<Material> m_Material = nullptr;
    };
}