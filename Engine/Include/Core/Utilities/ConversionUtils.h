
#pragma once

#include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Game/Components/Component.h"
#include "Core/Requirements/Components/SphereColliderComponent.h"
#include "Core/Utilities/Core.h"

namespace Mint::Core
{
    struct ConversionUtils
    {
        #define COMPARE_STRING_TO_MATERIAL_PROPERTY(InPropertyName, InPropertyType) if (InPropertyName == #InPropertyType) return MaterialPropertyType::InPropertyType;
        #define COMPARE_STRING_TO_COMPONENT_TYPE(InComponentName, InComponentType) if (InComponentName == #InComponentType) return ComponentType::InComponentType;
        #define COMPARE_STRING_TO_COLLISION_TYPE(InCollisionName, InCollisionType) if (InCollisionName == #InCollisionType) return CollisionChannel::InCollisionType;

        public:
            NO_DISCARD static MaterialPropertyType StringToMaterialPropertyType(const String& InString)
            {
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Bool);
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Int);
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Float);
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Vec2);
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Vec3);
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Vec4);
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Mat3);
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Mat4);
                COMPARE_STRING_TO_MATERIAL_PROPERTY(InString, Texture);

                ASSERT_MESSAGE(false, "ConversionUtils::StringToMaterialPropertyType - Unsupported material property!");
                return MaterialPropertyType::None;
            }


            NO_DISCARD static ComponentType StringToComponentType(const String& InString)
            {
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, MeshComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, CameraComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, DirectionalLightComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, PointLightComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, RotatingComponent);

                COMPARE_STRING_TO_COMPONENT_TYPE(InString, SplinePointComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, SphereColliderComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, MovementComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, SplineMovementComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, DestroySceneSwitchingComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, PlayerBehaviorComponent);
                COMPARE_STRING_TO_COMPONENT_TYPE(InString, ProjectileLifetimeComponent);

                ASSERT_MESSAGE(false, "ConversionUtils::StringToComponentType - Unsupported component type!");
                return ComponentType::None;
            }

            NO_DISCARD static CollisionChannel StringToCollisionType(const String& InString)
            {
                COMPARE_STRING_TO_COLLISION_TYPE(InString, None);
                COMPARE_STRING_TO_COLLISION_TYPE(InString, Player);
                COMPARE_STRING_TO_COLLISION_TYPE(InString, PlayerProjectile)
                COMPARE_STRING_TO_COLLISION_TYPE(InString, Enemy);
                COMPARE_STRING_TO_COLLISION_TYPE(InString, Finish);

                ASSERT_MESSAGE(false, "ConversionUtils::StringToCollisionType - Unsupported collision type!");
                return CollisionChannel::None;
            }


            NO_DISCARD static String CollisionTypeToString(const CollisionChannel InChannel)
            {
                if (InChannel == CollisionChannel::None) return "None";
                if (InChannel == CollisionChannel::Player) return "Player";
                if (InChannel == CollisionChannel::PlayerProjectile) return "PlayerProjectile";
                if (InChannel == CollisionChannel::Enemy) return "Enemy";
                if (InChannel == CollisionChannel::Finish) return "Finish";

                ASSERT_MESSAGE(false, "ConversionUtils::CollisionTypeToString - Unsupported collision type!");
                return "None";
            }


    };
}