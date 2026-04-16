#pragma once

#include "Core/Interfaces/Lifecycle.h"
#include "Core/Interfaces/TrackedObject.h"
#include "Core/Utilities/CoreMacros.h"
#include "Core/Utilities/Log.h"
#include "Core/Utilities/StringUtils.h"


namespace Mint::Core
{
    template <typename T>
    class ISubsystem: public ITrackedObject, public ILifecycle
    {
        virtual const char* GetLogCategory() const { return typeid(T).name(); }

        public:
            ISubsystem()
            {
                if (s_Instance == nullptr)
                {
                    s_Instance = static_cast<T*>(this);
                }
            }
            virtual ~ISubsystem() = default;

            static T& Get()
            {
                CHECK_MESSAGE(s_Instance != nullptr, "{} not initialized!", StringUtils::TryGetClassName<T>());
                return *s_Instance;
            }

        protected:
            inline static T* s_Instance = nullptr;
    };
}
