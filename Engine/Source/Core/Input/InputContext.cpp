
#include "Core/Input/InputContext.h"


namespace Mint::Core
{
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
