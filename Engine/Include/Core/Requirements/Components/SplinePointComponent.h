#pragma once

#include "Core/Game/Components/SceneComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SplinePointComponent: public SceneComponent
    {
        DECLARE_COMPONENT(SplinePointComponent);

        public:
            SplinePointComponent() = default;
            ~SplinePointComponent() override = default;

            void Init(GameObject* InGameObject) override;
            void Shutdown() override;

            void SetPriority(uint32 InPriority);
            NO_DISCARD FORCEINLINE uint32 GetPriority() const { return m_Priority; }

            void SetTangentToPreviousPoint(const Vector3& InTangent) { m_TangentToPreviousPoint = InTangent; }
            NO_DISCARD FORCEINLINE const Vector3& GetTangentToPreviousPoint() const { return m_TangentToPreviousPoint; }

            void SetTangentToNextPoint(const Vector3& InTangent) { m_TangentToNextPoint = InTangent; }
            NO_DISCARD FORCEINLINE const Vector3& GetTangentToNextPoint() const { return m_TangentToNextPoint; }


        private:

            uint32 m_Priority = 0;

            Vector3 m_TangentToPreviousPoint = Vec3::Forward;
            Vector3 m_TangentToNextPoint = Vec3::Back;

    };
}