#pragma once

#include <functional>
#include "DelegateBinding.h"
#include "DelegateHandle.h"
#include "Core/Utilities/Log.h"
#include "Core/Containers/Array.h"
#include "Core/Aliases/Memory.h"


namespace Mint::Core
{
    template<typename ...Args>
    class TDelegate
    {

        public:

            TDelegate(): m_DebugName(nullptr), m_InternalDelegateBinding(nullptr) {};
            TDelegate(const char* InDebugName): m_DebugName(InDebugName), m_InternalDelegateBinding(nullptr) {};

            DelegateHandle BindStatic(std::function<void(Args...)> InFunctionToBind)
            {
                static_assert(InFunctionToBind != nullptr, "Cannot bind nullptr function!");

                m_InternalDelegateBinding = std::make_unique<StaticDelegateBinding<Args...>>(InFunctionToBind);
                CHECK(m_InternalDelegateBinding.get() != nullptr);

                return m_InternalDelegateBinding->GetHandle();
            }

            template<typename Object>
            DelegateHandle BindShared(TSharedPtr<Object> CallerObject, void(Object::*InFunctionToBind)(Args...))
            {
                static_assert(InFunctionToBind != nullptr, "Cannot bind nullptr function!");

                m_InternalDelegateBinding = std::make_unique<SharedDelegateBinding<Object, Args...>>
                    (CallerObject, InFunctionToBind);
                CHECK(m_InternalDelegateBinding.get() != nullptr);

                return m_InternalDelegateBinding->GetHandle();
            }

            template<typename Object>
            DelegateHandle BindRaw(Object* CallerObject, void(Object::*InFunctionToBind)(Args...))
            {
                static_assert(std::is_base_of_v<ITrackedObject, Object>,
                    "BindRaw required Objects to derive from ITracked!");

                m_InternalDelegateBinding = std::make_unique<RawDelegateBinding<Object, Args...>>
                    (CallerObject, InFunctionToBind);
                CHECK(m_InternalDelegateBinding.get() != nullptr);

                return m_InternalDelegateBinding->GetHandle();
            }

            void Clear()
            {
                m_InternalDelegateBinding.reset();
            }

            void ExecuteIfBound(Args... InArgs)
            {
                if (m_InternalDelegateBinding.get())
                {
                    // if (m_DebugName && IsBound())
                    // {
                    //     MT_LOG_RAW(Info, "[Delegate] {} fired", m_DebugName);
                    // }

                    m_InternalDelegateBinding->ExecuteIfBound(InArgs...);
                }
            }

            NO_DISCARD bool IsBound()
            {
                return m_InternalDelegateBinding.get() && m_InternalDelegateBinding->IsValid();
            }

            void Remove(const DelegateHandle& InDelegateHandle)
            {
                if (m_InternalDelegateBinding->GetHandle() == InDelegateHandle)
                {
                    m_InternalDelegateBinding.reset();
                }
            }

    private:

        const char* m_DebugName;
        TUniquePtr<IDelegateBinding<Args...>> m_InternalDelegateBinding = nullptr;
    };

    template<typename ...Args>
    class TMulticastDelegate
    {
        public:

            TMulticastDelegate(): m_DebugName(nullptr) {}
            TMulticastDelegate(const char* InDebugName): m_DebugName(InDebugName) {}


            DelegateHandle BindStatic(std::function<void(Args...)> InFunctionToBind)
            {
                m_InternalDelegateBindings.EmplaceBack(
                    std::make_unique<StaticDelegateBinding<Args...>>(InFunctionToBind));
                return m_InternalDelegateBindings.Back()->GetHandle();
            }

            template<typename Object>
            DelegateHandle BindShared(TSharedPtr<Object> CallerObject, void(Object::*InFunctionToBind)(Args...))
            {
                m_InternalDelegateBindings.EmplaceBack(
                    std::make_unique<SharedDelegateBinding<Object, Args...>>(CallerObject, InFunctionToBind));
                return m_InternalDelegateBindings.Back()->GetHandle();
            }

            template<typename Object>
            DelegateHandle BindRaw(Object* CallerObject, void(Object::*InFunctionToBind)(Args...))
            {
                static_assert(std::is_base_of_v<ITrackedObject, Object>,
                    "BindRaw required Objects to derive from ITracked!");

                m_InternalDelegateBindings.EmplaceBack(
                    std::make_unique<RawDelegateBinding<Object, Args...>>(CallerObject, InFunctionToBind));
                return m_InternalDelegateBindings.Back()->GetHandle();
            }

            void Clear()
            {
                m_InternalDelegateBindings.Empty();
            }

            void Broadcast(Args... InArgs)
            {
                // if (m_DebugName && IsBound())
                // {
                //     MT_LOG_RAW(Info, "[Delegate] {} fired", m_DebugName);
                // }

                for (int i = 0; i < m_InternalDelegateBindings.Num(); i++)
                {
                    m_InternalDelegateBindings[i]->ExecuteIfBound(InArgs...);
                }
            }

            NO_DISCARD bool IsBound()
            {
                for (int32 Index = 0; Index < m_InternalDelegateBindings.Num(); Index++)
                {
                    if (m_InternalDelegateBindings[Index]->IsValid())
                    {
                        return true;
                    }
                }
                return false;
            }

            void Remove(const DelegateHandle& InDelegateHandle)
            {
                for (int i = 0; i < m_InternalDelegateBindings.Num(); i++)
                {
                    if (InDelegateHandle == m_InternalDelegateBindings[i]->GetHandle())
                    {
                        m_InternalDelegateBindings.SwapToBackAndPop(i);
                        return;
                    }
                }
            }

        private:

            const char* m_DebugName;
            TArray<TUniquePtr<IDelegateBinding<Args...>>> m_InternalDelegateBindings;
    };
}

#define DEFINE_DELEGATE(Name)\
    using Name##Delegate = Mint::Core::TDelegate<>;\
    Name##Delegate Name{#Name}

#define DEFINE_DELEGATE_ONE_PARAM(Name, ParamType1)\
    using Name##Delegate = Mint::Core::TDelegate<ParamType1>;\
    Name##Delegate Name{#Name}

#define DEFINE_DELEGATE_TWO_PARAMS(Name, ParamType1, ParamType2)\
    using Name##Delegate = Mint::Core::TDelegate<ParamType1, ParamType2>;\
    Name##Delegate Name{#Name}


#define DEFINE_STATIC_DELEGATE(Name)\
    using Name##Delegate = Mint::Core::TDelegate<>;\
    inline static Name##Delegate Name{#Name}

#define DEFINE_STATIC_DELEGATE_ONE_PARAM(Name, ParamType1)\
    using Name##Delegate = Mint::Core::TDelegate<ParamType1>;\
    inline static Name##Delegate Name{#Name}

#define DEFINE_STATIC_DELEGATE_TWO_PARAMS(Name, ParamType1, ParamType2)\
    using Name##Delegate = Mint::Core::TDelegate<ParamType1, ParamType2>;\
    inline static Name##Delegate Name{#Name}


#define DEFINE_MULTICAST_DELEGATE(Name)\
    using Name##Delegate = Mint::Core::TMulticastDelegate<>;\
    Name##Delegate Name{#Name}

#define DEFINE_MULTICAST_DELEGATE_ONE_PARAM(Name, ParamType1)\
    using Name##Delegate = Mint::Core::TMulticastDelegate<ParamType1>;\
    Name##Delegate Name{#Name}

#define DEFINE_MULTICAST_DELEGATE_TWO_PARAMS(Name, ParamType1, ParamType2)\
    using Name##Delegate = Mint::Core::TMulticastDelegate<ParamType1,ParamType2>;\
    Name##Delegate Name{#Name}

#define DEFINE_MULTICAST_DELEGATE_THREE_PARAMS(Name, ParamType1, ParamType2, ParamType3)\
    using Name##Delegate = Mint::Core::TMulticastDelegate<ParamType1,ParamType2,ParamType3>;\
    Name##Delegate Name{#Name}

#define DEFINE_MULTICAST_DELEGATE_FOUR_PARAMS(Name, ParamType1, ParamType2, ParamType3, ParamType4)\
    using Name##Delegate = Mint::Core::TMulticastDelegate<ParamType1,ParamType2,ParamType3,ParamType4>;\
    Name##Delegate Name{#Name}


#define DEFINE_STATIC_MULTICAST_DELEGATE(Name)\
    using Name##Delegate = Mint::Core::TMulticastDelegate<>;\
    inline static Name##Delegate Name{#Name}

#define DEFINE_STATIC_MULTICAST_DELEGATE_ONE_PARAM(Name, ParamType1)\
    using Name##Delegate = Mint::Core::TMulticastDelegate<ParamType1>;\
    inline static Name##Delegate Name{#Name}

#define DEFINE_STATIC_MULTICAST_DELEGATE_TWO_PARAMS(Name, ParamType1, ParamType2)\
    using Name##Delegate = Mint::Core::TMulticastDelegate<ParamType1,ParamType2>;\
    inline static Name##Delegate Name{#Name}