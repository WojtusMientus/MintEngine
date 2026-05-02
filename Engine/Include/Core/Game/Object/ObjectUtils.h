#pragma once

#include "Core/Interfaces/LifecycleState.h"
#include "Core/Utilities/Core.h"
#include <type_traits>


namespace Mint::Core
{
    class IObject;
    class IComponent;


    template <typename Object>
    NO_DISCARD FORCEINLINE bool IsValidRaw(const Object* InObject)
    {
        return InObject != nullptr;
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsInitializedRaw(const ObjectType* InObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return IsValidRaw(InObject) && InObject->IsInitialized();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsInitialized(const TWeakObjectPtr<ObjectType>& InWeakObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return InWeakObject.IsValid() && InWeakObject.Get()->IsInitialized();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsValidInitGameRaw(const ObjectType* InObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return IsValidRaw(InObject) && InObject->IsPendingInitGame();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsValidInitGame(const TWeakObjectPtr<ObjectType>& InWeakObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return InWeakObject.IsValid() && InWeakObject.Get()->IsPendingInitGame();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsValidStartGameRaw(const ObjectType* InObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return IsValidRaw(InObject) && InObject->IsPendingStartGame();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsValidStartGame(const TWeakObjectPtr<ObjectType>& InWeakObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return InWeakObject.IsValid() && InWeakObject.Get()->IsPendingStartGame();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsValidEditorRaw(const ObjectType* InObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return IsValidRaw(InObject) && InObject->IsAlive();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsValidEditor(const TWeakObjectPtr<ObjectType>& InWeakObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return InWeakObject.IsValid() && InWeakObject.Get()->IsAlive();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsValidGameRaw(const ObjectType* InObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return IsValidRaw(InObject) && InObject->IsActive();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsValidGame(const TWeakObjectPtr<ObjectType>& InWeakObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return InWeakObject.IsValid() && InWeakObject.Get()->IsActive();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsPendingDestroyRaw(const ObjectType* InObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return IsValidRaw(InObject) && InObject->IsPendingDestroy();
    }

    template <typename ObjectType>
    NO_DISCARD FORCEINLINE bool IsPendingDestroy(const TWeakObjectPtr<ObjectType>& InWeakObject)
    {
        static_assert(std::is_base_of_v<ILifecycleState, ObjectType>,
            "Object must be a subclass of ILifecycleState!");

        return InWeakObject.IsValid() && InWeakObject.Get()->IsPendingDestroy();
    }
}
