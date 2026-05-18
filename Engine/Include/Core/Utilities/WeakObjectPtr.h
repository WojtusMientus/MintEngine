
#pragma once

#include <type_traits>
#include "Core/Interfaces/TrackedObject.h"


namespace Mint::Core
{
    template<typename T>
    class TWeakObjectPtr
    {
        public:
            static_assert(std::is_base_of_v<ITrackedObject, T>, "T must be ITrackedObject!");

            TWeakObjectPtr() = default;
            TWeakObjectPtr(T* InObject) : m_ObjectPtr(InObject)
            {
                if (m_ObjectPtr)
                {
                    m_LifetimeFlag = InObject->GetWeakPtr();
                }
            }


            NO_DISCARD T* Get() const { return IsValid() ? m_ObjectPtr : nullptr; }
            NO_DISCARD FORCEINLINE bool IsValid() const { return !m_LifetimeFlag.expired() && m_ObjectPtr != nullptr; }

            NO_DISCARD T* operator->() const { return Get(); }

        private:
            T* m_ObjectPtr = nullptr;
            TWeakPtr<bool> m_LifetimeFlag;
    };
}
