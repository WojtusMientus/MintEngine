
#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct GameDelegates
    {

        DEFINE_STATIC_MULTICAST_DELEGATE(OnWorldPreInitPlay);

        DEFINE_STATIC_MULTICAST_DELEGATE(OnWorldInitPlay);
        DEFINE_STATIC_MULTICAST_DELEGATE(OnWorldStartPlay);

        DEFINE_STATIC_MULTICAST_DELEGATE(OnWorldPreEndPlay);

        DEFINE_STATIC_MULTICAST_DELEGATE(OnWorldEndPlay);
        DEFINE_STATIC_MULTICAST_DELEGATE(OnWorldPostEndPlay);
    };
}
