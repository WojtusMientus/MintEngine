#pragma once

#include "Core/Aliases/Types.h"
#include "Core/Utilities/CoreMacros.h"

namespace Mint::Core
{
    class INameable
    {
        public:
            virtual ~INameable() = default;

            void SetName(const String& InName) { m_Name = InName; }
            NO_DISCARD FORCEINLINE const String& GetName() const { return m_Name; }

        private:

            String m_Name = "DefaultName";
    };
}
