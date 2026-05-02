#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class TransformComponentDrawer
    {
        public:

            static void DrawObjectTransform(Transform& InTransform);
            static void DrawComponentTransform(Transform& InTransform);

        private:

            static void DrawTransformInternal(Transform& InTransform, const char* InTransformLabel);

            static void DrawRow(const char* InValueName, Vector3& InValueToChange, Transform& InTransform,
                void(Transform::*InFunctionToBind)(const Vector3&));
    };
}