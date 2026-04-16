#pragma once


namespace Mint::Core
{
    struct StringUtils
    {
        template<typename T>
        static const char *TryGetClassName()
        {
            const char* ClassName = typeid(T).name();
            const char* LastScopeResolution = strrchr(ClassName, ':');
            return LastScopeResolution ? LastScopeResolution + 1 : ClassName;
        }
    };
}