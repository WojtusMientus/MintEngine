
#pragma once
#include "CoreMacros.h"
#include "WeakObjectPtr.h"
#include "Core/Aliases/Types.h"
#include "Core/Containers/Array.h"
#include "Core/Game/Object/ObjectUtils.h"


namespace Mint::Core
{
    struct ArrayUtils
    {

        template<typename ObjectType>
        NO_DISCARD static int32 FindWeakObjectIndex(const TArray<TWeakObjectPtr<ObjectType>>& InArrayToScan,
            const ObjectType* InComponent)
        {
            if (!IsValidRaw(InComponent) || InArrayToScan.IsEmpty())
            {
                return INVALID_INDEX;
            }

            for (int32 Index = 0; Index < InArrayToScan.Num(); Index++)
            {
                const TWeakObjectPtr<ObjectType>& CurrentObject = InArrayToScan[Index];
                if (CurrentObject.IsValid() && CurrentObject.Get() == InComponent)
                {
                    return Index;
                }
            }
            return INVALID_INDEX;
        }

    };
}
