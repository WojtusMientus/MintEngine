#pragma once

#include "Core/Game/Object/GameObject.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class ObjectDrawer
    {
        public:

            static void DrawObject(GameObject& InGameObjectToDraw);
    };

}
