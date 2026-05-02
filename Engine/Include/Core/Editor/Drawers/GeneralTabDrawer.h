#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class INameable;
    class IComponent;
    class GameObject;

    class GeneralTabDrawer
    {
        public:

            static void DrawObjectGeneralTab(INameable& InGameObjectToDraw);
            static void DrawComponentGeneralTab(INameable& InComponentToDraw);

        private:

            static void DrawTabInternal(const char* InInputTextFieldName, INameable& InNameableObjectToDraw);

            static void DrawNameLabel(const char* InInputTextFieldName);
            static void DrawNameInputField(INameable& InNameableObjectToDraw);

            inline static char m_InputBuffer[128] = {};
    };
}