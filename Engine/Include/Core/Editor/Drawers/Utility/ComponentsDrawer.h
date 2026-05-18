#pragma once

#include "Core/Utilities/Core.h"
#include "Core/Game/Components/Component.h"


namespace Mint::Core
{
    class ComponentsDrawer
    {
        DEFINE_STATIC_LOG_CATEGORY(ComponentDrawerRegistry)

        public:

            static void DrawComponent(const TWeakObjectPtr<IComponent>& InComponent);


        private:

            static void DrawComponentInternal(IComponent& InComponent);


            template<typename ComponentClass, void(*ComponentDrawerFunction)(ComponentClass&)>
            static void DrawComponentInternalTemplate(IComponent& InComponent)
            {
                static_assert(std::is_base_of_v<IComponent, ComponentClass>, "ComponentClass must derive from IComponent!");
                ASSERT_MESSAGE(InComponent.GetType() == ComponentClass::StaticType(),
                    "ComponentDrawerRegistry::DrawComponentInternal - Invalid ComponentType");

                ComponentDrawerFunction(static_cast<ComponentClass&>(InComponent));
            }

            static TMap<ComponentType, Function<void(IComponent&)>> m_ComponentDrawerRegistry;
    };
}