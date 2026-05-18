#pragma once

#include "Core/Interfaces/EditorUI.h"
#include "Core/Assets/Textures/Texture.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class TextureSettingsMenuUI: public IEditorUI
    {
        public:
            TextureSettingsMenuUI() = default;
            ~TextureSettingsMenuUI() override;

            void ImGuiUpdate(float32 InDeltaTime) override;

        private:

            void DrawTextureMinFilterRow();
            void DrawTextureMagFilterRow();

            void DrawMinFilterCombo();
            void DrawMagFilterCombo();

            static void DrawLabelInternal(const char* InLabel);


            inline static int32 m_SelectedMinFilterIndex = 5;
            inline static int32 m_SelectedMagFilterIndex = 1;

            inline static TArray<const char*> m_TextureMinFilteringNames = {"Nearest", "Linear", "Nearest Mipmap Nearest",
                "Linear Mipmap Nearest", "Nearest Mipmap Linear", "Linear Mipmap Linear"};
            inline static TArray<const char*> m_TextureMagFilteringNames = {"Nearest", "Linear"};

            inline static TArray<TextureMinFiltering> m_TextureMinFilteringTypes = {
                TextureMinFiltering::Nearest, TextureMinFiltering::Linear, TextureMinFiltering::NearestMipmapNearest,
                TextureMinFiltering::LinearMipmapNearest, TextureMinFiltering::NearestMipmapLinear,
                TextureMinFiltering::LinearMipmapLinear };
            inline static TArray<TextureMagFiltering> m_TextureMagFilteringTypes = { TextureMagFiltering::Nearest,
                TextureMagFiltering::Linear};
    };
}