
#pragma once
#include "Core/Interfaces/EditorUI.h"
#include "Core/Interfaces/TrackedObject.h"


namespace Mint::Core
{

    enum class EditorPanelType: uint8
    {
        Hierarchy,
        Details,
        Viewport,
        ShadowMap,
    };


    class EditorPanel: public IEditorUI, public ITrackedObject
    {
        public:
            EditorPanel() = default;
            ~EditorPanel() override = default;

            void ImGuiUpdate(float32 InDeltaTime) final override
            {
                if (!m_IsVisible)
                {
                    return;
                }

                ImGuiUpdateInternal(InDeltaTime);
            }

            NO_DISCARD virtual EditorPanelType GetType() const = 0;
            NO_DISCARD virtual const char* GetPanelName() const = 0;

            void SetVisibility(bool InIsVisible) { m_IsVisible = InIsVisible; }
            NO_DISCARD FORCEINLINE bool IsVisible() const { return m_IsVisible; }

            void ToggleVisibility() { m_IsVisible = !m_IsVisible; }

        protected:

            virtual void ImGuiUpdateInternal(float32 InDeltaTime) = 0;

        private:

            bool m_IsVisible = true;
    };

#define DECLARE_EDITOR_PANEL(InPanelType)\
    public: \
        NO_DISCARD static constexpr EditorPanelType StaticType()\
        { \
            return Mint::Core::EditorPanelType::InPanelType; \
        } \
        \
        NO_DISCARD EditorPanelType GetType() const override \
        { \
            return StaticType(); \
        } \
        \
        NO_DISCARD const char* GetPanelName() const override \
        { \
            return #InPanelType; \
        } \
        private: \
        DEFINE_LOG_CATEGORY(InPanelType);
}



