
#pragma once

#include "Core/Assets/Shaders/Management/ShaderMetaData.h"
#include "Core/Game/Components/Component.h"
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

                ASSERT_MESSAGE(false, "ConversionUtils::StringToComponentType - Unsupported component type!");
                return ComponentType::None;
            }
    };
}