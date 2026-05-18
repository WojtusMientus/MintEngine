
#include "Core/Editor/Drawers/ObjectDrawer.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "../../../../Include/Core/Editor/Drawers/Components/TransformComponentDrawer.h"


namespace Mint::Core
{
    void ObjectDrawer::DrawObject(GameObject& InGameObjectToDraw)
    {
        GeneralTabDrawer::DrawObjectGeneralTab(InGameObjectToDraw);
        TransformComponentDrawer::DrawObjectTransform(InGameObjectToDraw.GetTransform());
    }
}
