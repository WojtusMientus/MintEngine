#pragma once

#include "DelegateHandle.h"
#include <functional>
#include "Core/Aliases/Memory.h"
#include "Core/Utilities/WeakObjectPtr.h"


namespace Mint::Core
{
    template<typename ...Args>
    class IDelegateBinding
    {
        public:

            IDelegateBinding()
            {
                m_InternalDelegateHandle = DelegateHandle::CreateHandle();
            }

            virtual ~IDelegateBinding() = default;

            virtual bool IsValid() = 0;
            virtual void ExecuteIfBound(Args... InArgs) = 0;

            inline DelegateHandle GetHandle() { return m_InternalDelegateHandle; }

        protected:

            DelegateHandle m_InternalDelegateHandle;
    };

    template<typename ...Args>
    class StaticDelegateBinding: public IDelegateBinding<Args...>
    {
        public:
            StaticDelegateBinding() = delete;
            StaticDelegateBinding(std::function<void(Args...)> InFunctionToBind):
                IDelegateBinding<Args...>(), m_BoundFunction(InFunctionToBind) {}


            bool IsValid() override
            {
                return m_BoundFunction != nullptr;
            }

            void ExecuteIfBound(Args... InArgs) override
            {
                if (IsValid())
                {
                    m_BoundFunction(std::forward<Args>(InArgs)...);
                }
            }

        private:

            std::function<void(Args...)> m_BoundFunction = nullptr;
    };


    template<typename Object, typename ...Args>
    class SharedDelegateBinding: public IDelegateBinding<Args...>
    {
        public:

            SharedDelegateBinding() = delete;
            SharedDelegateBinding(TSharedPtr<Object> InObjectCaller, void(Object::*InFunctionToCall)(Args...)):
                IDelegateBinding<Args...>(),
                m_WeakObjectReference(InObjectCaller), m_BoundDelegateFunction(InFunctionToCall) {}

            bool IsValid() override
            {
                return !m_WeakObjectReference.expired();
            }

            void ExecuteIfBound(Args... InArgs) override
            {
                if (IsValid())
                {
                    (m_WeakObjectReference.lock().get()->*m_BoundDelegateFunction)(std::forward<Args>(InArgs)...);
                }
            }

        private:

            TWeakPtr<Object> m_WeakObjectReference;
            void(Object::*m_BoundDelegateFunction)(Args...);
    };

    template<typename Object, typename ...Args>
    class RawDelegateBinding: public IDelegateBinding<Args...>
    {
        public:

            RawDelegateBinding() = delete;
            RawDelegateBinding(Object* InObjectCaller, void(Object::*InFunctionToCall)(Args...)):
                IDelegateBinding<Args...>(), m_WeakObjectReference(InObjectCaller),
                 m_BoundDelegateFunction(InFunctionToCall)
            {
            }

            bool IsValid() override
            {
                return m_WeakObjectReference.IsValid();
            }

            void ExecuteIfBound(Args... InArgs) override
            {
                if (IsValid())
                {
                    (m_WeakObjectReference.Get()->*m_BoundDelegateFunction)(std::forward<Args>(InArgs)...);
                }
            }

        private:

            TWeakObjectPtr<Object> m_WeakObjectReference;
            void(Object::*m_BoundDelegateFunction)(Args...);
    };
}
