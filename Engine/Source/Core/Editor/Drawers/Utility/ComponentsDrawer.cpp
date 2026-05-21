
#include "Core/Editor/Drawers/Utility/ComponentsDrawer.h"

#include "Core/Editor/Drawers/Components/CameraComponentDrawer.h"
#include "Core/Editor/Drawers/Components/DirectionalLightComponentDrawer.h"
#include "Core/Editor/Drawers/Components/MeshComponentDrawer.h"
#include "Core/Editor/Drawers/Components/PointLightComponentDrawer.h"
#include "Core/Editor/Drawers/Components/RotatingComponentDrawer.h"

#include "Core/Game/Components/MeshComponent.h"
#include "Core/Game/Components/CameraComponent.h"
#include "Core/Game/Components/Light/DirectionalLightComponent.h"
#include "Core/Game/Components/Light/PointLightComponent.h"
#include "Core/Game/Components/RotatingComponent.h"
#include "Core/Requirements/Components/DestroySceneSwitchingComponent.h"
#include "Core/Requirements/Components/MovementComponent.h"
#include "Core/Requirements/Components/PlayerBehaviorComponent.h"
#include "Core/Requirements/Components/SphereColliderComponent.h"
#include "Core/Requirements/Components/SplineMovementComponent.h"
#include "Core/Requirements/Components/SplinePointComponent.h"
#include "Core/Requirements/Drawers/DestroySceneSwitchingComponentDrawer.h"
#include "Core/Requirements/Drawers/MovementComponentDrawer.h"
#include "Core/Requirements/Drawers/PlayerBehaviorComponentDrawer.h"
#include "Core/Requirements/Drawers/SphereColliderComponentDrawer.h"
#include "Core/Requirements/Drawers/SplineMovementComponentDrawer.h"
#include "Core/Requirements/Drawers/SplinePointComponentDrawer.h"


namespace Mint::Core
{
    void ComponentsDrawer::DrawComponent(const TWeakObjectPtr<IComponent>& InComponent)
    {
        if (!InComponent.IsValid())
        {
            return;
        }

        IComponent& ComponentRef = *InComponent.Get();
        DrawComponentInternal(ComponentRef);
    }

    void ComponentsDrawer::DrawComponentInternal(IComponent& InComponent)
    {
        ComponentType Type = InComponent.GetType();

        auto MapIterator = m_ComponentDrawerRegistry.find(Type);
        if (MapIterator == m_ComponentDrawerRegistry.end())
        {
            MT_LOG_WARNING_RAW("DrawerRegistry::GetDrawerFunction - No matching drawer in registry: {}", InComponent.GetComponentTypeName());
            return;
        }

        (MapIterator->second)(InComponent);
    }


    TMap<ComponentType, Function<void(IComponent&)>> ComponentsDrawer::m_ComponentDrawerRegistry =
        { {ComponentType::MeshComponent,
                &ComponentsDrawer::DrawComponentInternalTemplate<MeshComponent, &MeshComponentDrawer::DrawComponent>},

             {ComponentType::CameraComponent,
                 &ComponentsDrawer::DrawComponentInternalTemplate<CameraComponent, &CameraComponentDrawer::DrawComponent>},

             {ComponentType::DirectionalLightComponent,
                 &ComponentsDrawer::DrawComponentInternalTemplate<DirectionalLightComponent, &DirectionalLightComponentDrawer::DrawComponent>},

             {ComponentType::PointLightComponent,
                 &ComponentsDrawer::DrawComponentInternalTemplate<PointLightComponent, &PointLightComponentDrawer::DrawComponent>},

             {ComponentType::RotatingComponent,
                 &ComponentsDrawer::DrawComponentInternalTemplate<RotatingComponent, &RotatingComponentDrawer::DrawComponent>},



             {ComponentType::SplinePointComponent,
                 &ComponentsDrawer::DrawComponentInternalTemplate<SplinePointComponent, &SplinePointComponentDrawer::DrawComponent>},

             {ComponentType::SphereColliderComponent,
                 &ComponentsDrawer::DrawComponentInternalTemplate<SphereColliderComponent, &SphereColliderComponentDrawer::DrawComponent>},

                {ComponentType::MovementComponent,
                &ComponentsDrawer::DrawComponentInternalTemplate<MovementComponent, &MovementComponentDrawer::DrawComponent>},

            {ComponentType::SplineMovementComponent,
            &ComponentsDrawer::DrawComponentInternalTemplate<SplineMovementComponent, &SplineMovementComponentDrawer::DrawComponent>},

            {ComponentType::DestroySceneSwitchingComponent,
            &ComponentsDrawer::DrawComponentInternalTemplate<DestroySceneSwitchingComponent, &DestroySceneSwitchingComponentDrawer::DrawComponent>},

            {ComponentType::PlayerBehaviorComponent,
            &ComponentsDrawer::DrawComponentInternalTemplate<PlayerBehaviorComponent, &PlayerBehaviorComponentDrawer::DrawComponent>}
        };
}
