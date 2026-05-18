#pragma once

#include "Core/Utilities/CoreMacros.h"
#include "Core/Aliases/Types.h"


namespace Mint::Core
{
    struct DelegateHandle
    {
        static constexpr uint32 InvalidDelegateHandleID = 0;
        static constexpr uint32 StartingValidDelegateHandleID = 1;

        public:

            DelegateHandle() = default;
            DelegateHandle(const DelegateHandle& Other) { m_DelegateHandleID = Other.m_DelegateHandleID; }

            static DelegateHandle CreateHandle()
            {
                DelegateHandle NewHandle;
                NewHandle.m_DelegateHandleID = s_NextDelegateHandleID++;
                return NewHandle;
            }

            void Clear()
            {
                m_DelegateHandleID = InvalidDelegateHandleID;
            }

            NO_DISCARD bool IsValid() const
            {
                return m_DelegateHandleID != InvalidDelegateHandleID;
            }

            NO_DISCARD bool operator==(const DelegateHandle& OtherHandle) const
            {
                return m_DelegateHandleID == OtherHandle.m_DelegateHandleID;
            }

        private:

            uint32 m_DelegateHandleID;

            inline static uint32 s_NextDelegateHandleID = StartingValidDelegateHandleID;
    };
}
