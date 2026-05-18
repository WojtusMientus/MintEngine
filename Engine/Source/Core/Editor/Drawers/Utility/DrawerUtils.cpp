
#include "Core/Editor/Drawers/Utility/DrawerUtils.h"
#include "Core/Editor/Drawers/Components/TransformComponentDrawer.h"
#include "Core/Editor/Drawers/Utility/GeneralTabDrawer.h"
#include "Core/Game/Object/GameObject.h"


namespace Mint::Core
{
    void DrawerUtils::DrawObject(GameObject* InObjectPointer)
    {
        ASSERT_MESSAGE_RETURN(IsValidRaw(InObjectPointer), "DrawerUtils::DrawObject - Invalid GameObject!");

        GeneralTabDrawer::DrawObjectGeneralTab(*InObjectPointer);
        TransformComponentDrawer::DrawObjectTransform(InObjectPointer->GetTransform());
    }
}
