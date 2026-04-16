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

            DelegateHandle(): m_DelegateHandleID(InvalidDelegateHandleID)
            {
            }

            DelegateHandle(const DelegateHandle& Other)
            {
                m_DelegateHandleID = Other.m_DelegateHandleID;
            }

            void Bind()
            {
                m_DelegateHandleID = s_NextDelegateHandleID++;
            }

            void Clear()
            {
                m_DelegateHandleID = 0;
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

            inline static uint32 s_NextDelegateHandleID = StartingValidDelegateHandleID;
            uint32 m_DelegateHandleID;
    };
}
