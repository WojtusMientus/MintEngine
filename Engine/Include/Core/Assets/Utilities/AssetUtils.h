
#pragma once

#include "AssetEnums.h"
#include "Core/Aliases/Types.h"
#include "Core/Utilities/CoreMacros.h"
#include "Core/Utilities/Log.h"


namespace Mint::Core
{
    struct AssetUtils
    {
        template<typename ...Args>
        static void HandleAssetLoadFailure(bool InLoadedProperly, AssetLoadContext InContext,
            fmt::format_string<Args...> InFormat, Args&&... InArgs)
        {
            if (InContext == AssetLoadContext::Engine)
            {
                CHECK_MESSAGE(InLoadedProperly, InFormat, std::forward<Args>(InArgs)...);
            }
            else if (InContext == AssetLoadContext::Runtime)
            {
                ASSERT_MESSAGE(InLoadedProperly, InFormat, std::forward<Args>(InArgs)...);
            }
        }
    };
}
