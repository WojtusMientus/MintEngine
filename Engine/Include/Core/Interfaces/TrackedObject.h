#pragma once

#include "Core/Aliases/Memory.h"


namespace Mint::Core
{
    class ITrackedObject
    {
        public:
            ITrackedObject(): m_bIsAlive(std::make_shared<bool>(true)) {}
            virtual ~ITrackedObject() { *m_bIsAlive = false; }

            TWeakPtr<bool> GetWeakPtr() { return m_bIsAlive; }

        private:

            TSharedPtr<bool> m_bIsAlive;
    };
}
