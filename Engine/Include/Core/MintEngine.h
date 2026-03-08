// Copyright (c) 2026 WojtusMientus. All rights reserved.

#pragma once

#include "Core/Core.h"


namespace Mint
{
    /**
     *
     */
    class __declspec(dllexport) MintEngine
    {
    public:
        MintEngine();
        virtual ~MintEngine();

        void Run();
    };
}
