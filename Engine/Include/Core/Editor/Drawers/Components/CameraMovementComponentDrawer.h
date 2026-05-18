#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class EditorCameraMovementComponent;

    class CameraMovementComponentDrawer
    {
        public:

            static void DrawComponent(EditorCameraMovementComponent& InCameraMovementComponent);

        private:

            static void DrawCameraMovementSpeedUI(EditorCameraMovementComponent& InCameraMovementComponent);
            static void DrawCameraRotationSpeedUI(EditorCameraMovementComponent& InCameraMovementComponent);

            static void DrawLabelInternal(const char* InLabel);


    };
}