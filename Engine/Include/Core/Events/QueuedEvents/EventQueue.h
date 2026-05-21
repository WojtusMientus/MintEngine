#pragma once

#include "QueuedEvents.h"
#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class EventQueue: public ISubsystem<EventQueue>
    {
        DEFINE_LOG_CATEGORY(EventQueue)

        public:
            EventQueue();
            ~EventQueue() override;

            void Update(float32 InDeltaTime) override;

            template<typename Object, typename... Args, typename... CallArgs>
            void EnqueueRaw(Object* InObject, void(Object::*InFunctionToBind)(Args...),
                CallArgs&&... InCallArgs)
            {
                static_assert(std::is_base_of_v<ITrackedObject, Object>, "EnqueueRaw required Objects to derive from ITracked!");
                static_assert(sizeof...(Args) == sizeof...(CallArgs), "Argument count does not match delegate signature!");

                m_InternalEventQueue.emplace(std::make_unique<QueuedEvent<Args...>>(InObject, InFunctionToBind,
                    std::forward<CallArgs>(InCallArgs)...));
            }

            template<typename... Args, typename... CallArgs>
            void EnqueueStaticDelegate(TDelegate<Args...>* InDelegatePointer, CallArgs&&... InCallArgs)
            {
                static_assert(sizeof...(Args) == sizeof...(CallArgs), "Argument count does not match delegate signature!");

                m_InternalEventQueue.emplace(std::make_unique<QueuedEvent<Args...>>(InDelegatePointer, std::forward<CallArgs>(InCallArgs)...));
            }

            template<typename... Args, typename... CallArgs>
            void EnqueueStaticMulticast(TMulticastDelegate<Args...>* InMulticastDelegatePointer, CallArgs&&... InCallArgs)
            {
                static_assert(sizeof...(Args) == sizeof...(CallArgs), "Argument count does not match delegate signature!");

                m_InternalEventQueue.emplace(std::make_unique<QueuedEvent<Args...>>(InMulticastDelegatePointer, std::forward<CallArgs>(InCallArgs)...));
            }

            template<typename Object, typename... Args, typename... CallArgs>
            void EnqueueRawDelegate(Object* InObject, TDelegate<Args...> Object::*InObjectDelegatePointer,
                CallArgs&&... InCallArgs)
            {
                static_assert(std::is_base_of_v<ITrackedObject, Object>, "EnqueueRaw required Objects to derive from ITracked!");
                static_assert(sizeof...(Args) == sizeof...(CallArgs), "Argument count does not match delegate signature!");

                m_InternalEventQueue.emplace(std::make_unique<QueuedEvent<Args...>>(InObject, InObjectDelegatePointer,
                    std::forward<CallArgs>(InCallArgs)...));
            }

            template<typename Object, typename... Args, typename... CallArgs>
            void EnqueueRawMulticast(Object* InObject, TMulticastDelegate<Args...> Object::*InObjectMulticastDelegatePointer,
                CallArgs&&... InCallArgs)
            {
                static_assert(std::is_base_of_v<ITrackedObject, Object>, "EnqueueRaw required Objects to derive from ITracked!");
                static_assert(sizeof...(Args) == sizeof...(CallArgs), "Argument count does not match delegate signature!");

                m_InternalEventQueue.emplace(std::make_unique<QueuedEvent<Args...>>(InObject, InObjectMulticastDelegatePointer,
                    std::forward<CallArgs>(InCallArgs)...));
            }


            void Clear();


        private:

            void ExecuteDelegates();

            TQueue<TUniquePtr<IQueuedEvent>> m_InternalEventQueue;
    };
}