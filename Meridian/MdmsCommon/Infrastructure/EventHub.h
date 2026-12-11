// EventHub.h : publish/subscribe of data-change events to windows (replaces ad-hoc UpdateAllViews calls).
//
// Windows subscribe with a mask of MDMS_EV_* ids.  Publish() posts WM_MDMS_EVENT to each subscriber; it is
// safe to call from worker threads because only PostMessage is used (no cross-thread SendMessage).
//
#if !defined(MDMS_EVENTHUB_H__INCLUDED_)
#define MDMS_EVENTHUB_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

struct SEventSubscription
{
    HWND hWnd;
    int  nEventId;      // 0 = all events
};

class MDMSCOMMON_API CEventHub
{
public:
    static CEventHub* Instance();

    void Subscribe(HWND hWnd, int nEventId);
    void Unsubscribe(HWND hWnd);                       // removes every subscription of the window
    void Unsubscribe(HWND hWnd, int nEventId);
    int  Publish(int nEventId, long lKey);             // returns number of windows notified
    int  GetSubscriptionCount() const;
    BOOL IsSubscribed(HWND hWnd, int nEventId) const;

    // Pending-message counters are kept for diagnostics in the About box and the test suite.
    long GetPublishedCount() const { return m_lPublished; }

protected:
    CEventHub();
    CEventHub(const CEventHub&);               // not copyable (holds a critical section)
    CEventHub& operator=(const CEventHub&);

    mutable CCriticalSection m_cs;
    CArray<SEventSubscription, SEventSubscription&> m_subs;
    long m_lPublished;
};

#endif // !defined(MDMS_EVENTHUB_H__INCLUDED_)
