// Copyright (c) 2026 WojtusMientus. All rights reserved.

#pragma once


#ifdef MINT_PLATFORM_WINDOWS
    #ifdef MINT_BUILD_DLL
        #define MINT_API __declspec(dllexport)
    #else
        #define MINT_API __declspec(dllimport)
    #endif
#endif


