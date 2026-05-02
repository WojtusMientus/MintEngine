
#include "Core/Input/InputContext.h"

#include "Core/Game/Object/ObjectUtils.h"


namespace Mint::Core
{
    void InputContext::RemoveBinding(const DelegateHandle& InDelegateHandleToRemove)
    {
        int32 IndexToRemove = INVALID_INDEX;

        for (int Index = 0; Index < m_InputBindings.Num(); Index++)
        {

            if (IsValidRaw(m_InputBindings[Index].get()))
            {

            }
        }

        for (const TUniquePtr<IInputBinding>& IInputBinding : m_InputBindings)
        {
            if (IsValidRaw(IInputBinding.get()))
            {
                IInputBinding.get()->RemoveBinding(InDelegateHandleToRemove);
            }
        }
    }

    void InputContext::ClearBindings()
    {
        m_InputBindings.Empty();
    }

    void InputContext::DispatchInput(const KeyboardInputData& InKeyboardInputData,
        const MouseInputData& InMouseInputData)
    {
        for (int i = 0; i < m_InputBindings.Num(); i++)
        {
            if (m_InputBindings[i]->MatchesInput(InKeyboardInputData, InMouseInputData))
            {
                m_InputBindings[i]->BroadcastInput(InKeyboardInputData, InMouseInputData);
            }
        }
    }
}
