#pragma once

#include "Core/Aliases/Memory.h"
#include "Core/Utilities/CoreMacros.h"


namespace Mint::Core
{
    class ITrackedObject
    {
        public:
            ITrackedObject(): m_LifetimeFlag(std::make_shared<bool>(true)) {}
            virtual ~ITrackedObject() = default;

        private:

            NO_DISCARD TWeakPtr<bool> GetWeakPtr() const { return m_LifetimeFlag; }

            TSharedPtr<bool> m_LifetimeFlag;

            template<typename T>
            friend class TWeakObjectPtr;
    };
}
