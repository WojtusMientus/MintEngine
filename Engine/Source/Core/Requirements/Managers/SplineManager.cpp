
#include "Core/Requirements/Managers/SplineManager.h"
#include "Core/Utilities/ArrayUtils.h"


namespace Mint::Core
{
    SplineManager::~SplineManager() {}

    void SplineManager::Init()
    {
        ISubsystem<SplineManager>::Init();
        m_RegisteredSplinePoints.Reserve(m_MaxSplinePoints);
    }

    Vector3 SplineManager::GetPositionAlongTheSpline(float32 ValueT)
    {
        if (m_RegisteredSplinePoints.Num() < 2)
        {
            return Vec3::Zero;
        }

        const float32 FlooredValueT = Math::Floor(ValueT);

        const int32 StartingPointIndex = static_cast<int32>(ValueT) % (m_RegisteredSplinePoints.Num());
        const int32 SecondPointIndex = (StartingPointIndex + 1) % (m_RegisteredSplinePoints.Num());
        const float32 ActualValueT = ValueT - FlooredValueT;

        if (!m_RegisteredSplinePoints[StartingPointIndex].IsValid() || !m_RegisteredSplinePoints[SecondPointIndex].IsValid())
        {
            return Vec3::Zero;
        }

        SplinePointComponent& FirstPoint = *m_RegisteredSplinePoints[StartingPointIndex].Get();
        SplinePointComponent& SecondPoint = *m_RegisteredSplinePoints[SecondPointIndex].Get();

        const Vector3 FirstPointWorldLocation = FirstPoint.GetWorldLocation();
        const Vector3 SecondPointWorldLocation = SecondPoint.GetWorldLocation();

        const Vector3 FirstTangentToNextPoint = FirstPointWorldLocation + FirstPoint.GetTangentToNextPoint();
        const Vector3 SecondTangentToPreviousPoint = SecondPointWorldLocation + SecondPoint.GetTangentToPreviousPoint();

        const Vector3 FinalVector = CubicBezierSpline(FirstPointWorldLocation, FirstTangentToNextPoint,
            SecondTangentToPreviousPoint, SecondPointWorldLocation, ActualValueT);

        return FinalVector;
    }

    void SplineManager::RegisterSplinePoint(SplinePointComponent* InSplinePointComponent)
    {
        if (!IsValidRaw(InSplinePointComponent))
        {
            return;
        }

        m_RegisteredSplinePoints.Add(TWeakObjectPtr<SplinePointComponent>(InSplinePointComponent));
        UpdateSplinePointsPriorityList();
    }

    void SplineManager::UnRegisterSplinePoint(const SplinePointComponent* InSplinePointComponent)
    {
        if (!IsValidRaw(InSplinePointComponent))
        {
            return;
        }

        const int32 ComponentIndex = ArrayUtils::FindWeakObjectIndex(m_RegisteredSplinePoints, InSplinePointComponent);
        if (ComponentIndex != INVALID_INDEX)
        {
            m_RegisteredSplinePoints.RemoveAt(ComponentIndex);
        }
    }

    void SplineManager::UpdateSplinePointsPriorityList()
    {
        std::sort(m_RegisteredSplinePoints.begin(), m_RegisteredSplinePoints.end(), []
    (TWeakObjectPtr<SplinePointComponent> FirstSplinePoint, TWeakObjectPtr<SplinePointComponent> SecondSplinePoint)
{
    return FirstSplinePoint->GetPriority() > SecondSplinePoint->GetPriority();
});
    }

    Vector3 SplineManager::CubicBezierSpline(const Vector3& InPoint1, const Vector3& InPoint2, const Vector3& InPoint3,
        const Vector3& InPoint4, float32 InValueT) const
    {
        const Vector3 LerpPoint1Point2 = Math::Lerp(InPoint1, InPoint2, InValueT);
        const Vector3 LerpPoint2Point3 = Math::Lerp(InPoint2, InPoint3, InValueT);
        const Vector3 LerpPoint3Point4 = Math::Lerp(InPoint3, InPoint4, InValueT);

        const Vector3 LerpPoint1Point2Point3 = Math::Lerp(LerpPoint1Point2, LerpPoint2Point3, InValueT);
        const Vector3 LerpPoint2Point3Point4 = Math::Lerp(LerpPoint2Point3, LerpPoint3Point4, InValueT);

        return Math::Lerp(LerpPoint1Point2Point3, LerpPoint2Point3Point4, InValueT);
    }
}
