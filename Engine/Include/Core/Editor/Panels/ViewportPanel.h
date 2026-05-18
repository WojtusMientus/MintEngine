#pragma once

#include "Core/Editor/Panels/EditorPanel.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct ViewportProperties
    {
        int32 StartX = 0;
        int32 StartY = 0;

        int32 Width = 1600;
        int32 Height = 900;
    };

    class ViewportPanel: public EditorPanel
    {
        DECLARE_EDITOR_PANEL(Viewport);

        public:

            ViewportPanel() = default;
            ~ViewportPanel() override;

            void ImGuiUpdateInternal(float32 InDeltaTime) override;


            NO_DISCARD FORCEINLINE const ViewportProperties& GetViewportProperties() const
                { return m_ViewportProperties; }

            NO_DISCARD FORCEINLINE int32 GetViewportWidth() const { return m_ViewportProperties.Width; }
            NO_DISCARD FORCEINLINE int32 GetViewportHeight() const { return m_ViewportProperties.Height; }

        private:

            void HandleWindowHover() const;

            ViewportProperties m_ViewportProperties = ViewportProperties();

            bool m_WasWindowHovered = false;
            bool m_WasWindowHoveredLastFrame = false;
    };
}