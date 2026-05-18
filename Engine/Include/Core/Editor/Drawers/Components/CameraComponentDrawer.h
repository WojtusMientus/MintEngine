#pragma once

#include "Core/Camera/Camera.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class CameraComponent;

    class CameraComponentDrawer
    {
        public:

            static void DrawComponent(CameraComponent& InCameraComponent);
            static void DrawCameraComponentMenuItem(CameraComponent& InCameraComponent);

        private:

            static void DrawCameraTypeLabel();
            static void DrawCameraTypeCombo(CameraComponent& InCameraComponent);

            static void DrawTypeSpecificUI(CameraComponent& InCameraComponent);
            static void DrawPerspectiveSpecificUI(CameraComponent& InCameraComponent);
            static void DrawOrthographicSpecificUI(CameraComponent& InCameraComponent);

            static void DrawGeneralCameraUI(CameraComponent& InCameraComponent);

            static void DrawLabelInternal(const char* InLabel);

            static void DrawPerspectiveFOVUI(CameraComponent& InCameraComponent);
            static void DrawPerspectiveAspectRatioUI(CameraComponent& InCameraComponent);

            static void DrawNearPlaneUI(CameraComponent& InCameraComponent);
            static void DrawFarPlaneUI(CameraComponent& InCameraComponent);

            static void DrawOrthographicSizeUI(CameraComponent& InCameraComponent);

            static void DrawPriorityUI(CameraComponent& InCameraComponent);
            static void DrawEnabledUI(CameraComponent& InCameraComponent);

            static int32 ConvertCameraTypeToNameIndex(CameraType InCameraType);
            static CameraType ConvertIndexToCameraType(int32 InNameIndex);


            inline static TArray<const char*> m_CameraTypesNames = {"Perspective", "Orthographic"};
            inline static TArray<CameraType> m_CameraTypes = {CameraType::Perspective, CameraType::Orthographic};
    };
}