#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Requirements/Components/SplinePointComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SplineManager: public ISubsystem<SplineManager>
    {
        DEFINE_LOG_CATEGORY(SpilineManager)

        public:
            SplineManager() = default;
            ~SplineManager() override;

            void Init() override;


            NO_DISCARD Vector3 GetPositionAlongTheSpline(float32 ValueT);

            void RegisterSplinePoint(SplinePointComponent* InSplinePointComponent);
            void UnRegisterSplinePoint(const SplinePointComponent* InSplinePointComponent);

            void UpdateSplinePointsPriorityList();

        private:

            Vector3 CubicBezierSpline(const Vector3& InPoint1, const Vector3& InPoint2, const Vector3& InPoint3,
                const Vector3& InPoint4, float32 InValueT) const;

            TArray<TWeakObjectPtr<SplinePointComponent>> m_RegisteredSplinePoints;
            inline static uint32 m_MaxSplinePoints = 5;
    };
}
