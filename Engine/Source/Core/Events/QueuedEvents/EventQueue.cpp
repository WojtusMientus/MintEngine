
#include "Core/Events/QueuedEvents/EventQueue.h"
#include "Core/Game/Object/ObjectUtils.h"


namespace Mint::Core
{
    EventQueue::EventQueue() {}
    EventQueue::~EventQueue() {}

    void EventQueue::Update(float32 InDeltaTime)
    {
        ExecuteDelegates();
    }

    void EventQueue::Clear()
    {
        int32 CurrentQueueCount = m_InternalEventQueue.size();

        while (CurrentQueueCount-- > 0)
        {
            m_InternalEventQueue.pop();
        }
    }

    void EventQueue::ExecuteDelegates()
    {
        int32 CurrentQueueCount = m_InternalEventQueue.size();

        while (CurrentQueueCount-- > 0)
        {
            TUniquePtr<IQueuedEvent> CurrentEvent = std::move(m_InternalEventQueue.front());
            m_InternalEventQueue.pop();
            CurrentEvent->ExecuteEvent();
        }
    }
}
