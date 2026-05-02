
#include "Core/Game/Components/Test/RotatingComponentTest.h"
#include "Core/Game/Object/GameObject.h"

namespace Mint::Core
{
    void RotatingComponentTest::EngineUpdate(float32 InDeltaTime)
    {
        GameObject* ParentObject = GetParentObjectRaw();

        if (!IsValidRaw(ParentObject))
        {
            return;
        }

        m_CurrentAngle += InDeltaTime * m_RotationSpeed;
        ParentObject->SetWorldRotation(Math::AngleAxis(m_RotationAxis, m_CurrentAngle));
    }
}
