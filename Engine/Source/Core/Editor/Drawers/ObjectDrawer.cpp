
#include "Core/Editor/Drawers/ObjectDrawer.h"
#include "Core/Editor/Drawers/GeneralTabDrawer.h"
#include "Core/Editor/Drawers/TransformComponentDrawer.h"


namespace Mint::Core
{
    void ObjectDrawer::DrawObject(GameObject& InGameObjectToDraw)
    {
        GeneralTabDrawer::DrawObjectGeneralTab(InGameObjectToDraw);
        TransformComponentDrawer::DrawObjectTransform(InGameObjectToDraw.GetTransform());
    }
}
