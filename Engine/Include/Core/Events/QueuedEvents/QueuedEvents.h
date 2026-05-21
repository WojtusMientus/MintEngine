
#pragma once
#include "Core/Events/Delegates/Delegates.h"


namespace Mint::Core
{
    class IQueuedEvent
    {
        public:
            virtual ~IQueuedEvent() = default;

            virtual void ExecuteEvent() = 0;
    };


    template<typename... Args>
    class QueuedEvent: public IQueuedEvent
    {
        public:
            QueuedEvent() = default;
            ~QueuedEvent() override = default;

            template<typename Object, typename... CallArgs>
            QueuedEvent(Object* InObject, void(Object::*InFunctionToBind)(Args...), CallArgs&&... InCallArgs)
            {
                TWeakObjectPtr<Object> WeakObjectRef = TWeakObjectPtr<Object>(InObject);

                m_InternalDelegateLambda = [WeakObjectRef, InFunctionToBind, InCallArgs...]()
                {
                    if (WeakObjectRef.IsValid())
                    {
                        (WeakObjectRef.Get()->*InFunctionToBind)(InCallArgs...);
                    }
                };
            }

            template<typename... CallArgs>
            QueuedEvent(TDelegate<Args...>* InDelegatePointer, CallArgs&&... InCallArgs)
            {
                m_InternalDelegateLambda = [InDelegatePointer, InCallArgs...]()
                {
                    InDelegatePointer->ExecuteIfBound(InCallArgs...);
                };
            }

            template<typename... CallArgs>
            QueuedEvent(TMulticastDelegate<Args...>* InMulticastDelegatePointer, CallArgs&&... InCallArgs)
            {
                m_InternalDelegateLambda = [InMulticastDelegatePointer, InCallArgs...]()
                {
                    InMulticastDelegatePointer->Broadcast(InCallArgs...);
                };
            }

            template<typename Object, typename... CallArgs>
            QueuedEvent(Object* InObject, TDelegate<Args...> Object::*InObjectDelegatePointer, CallArgs&&... InCallArgs)
            {
                TWeakObjectPtr<Object> WeakObjectRef = TWeakObjectPtr<Object>(InObject);

                m_InternalDelegateLambda = [WeakObjectRef, InObjectDelegatePointer, InCallArgs...]()
                {
                    if (WeakObjectRef.IsValid())
                    {
                        (WeakObjectRef.Get()->*InObjectDelegatePointer).ExecuteIfBound(InCallArgs...);
                    }
                };
            }

            template<typename Object, typename... CallArgs>
            QueuedEvent(Object* InObject, TMulticastDelegate<Args...> Object::*InObjectMulticastDelegatePointer,
                CallArgs&&... InCallArgs)
            {
                TWeakObjectPtr<Object> WeakObjectRef = TWeakObjectPtr<Object>(InObject);

                m_InternalDelegateLambda = [WeakObjectRef, InObjectMulticastDelegatePointer, InCallArgs...]()
                {
                    if (WeakObjectRef.IsValid())
                    {
                        (WeakObjectRef.Get()->*InObjectMulticastDelegatePointer).Broadcast(InCallArgs...);
                    }
                };
            }

            void ExecuteEvent() override
            {
                m_InternalDelegateLambda();
            }

        private:
            Function<void()> m_InternalDelegateLambda;
    };
}
