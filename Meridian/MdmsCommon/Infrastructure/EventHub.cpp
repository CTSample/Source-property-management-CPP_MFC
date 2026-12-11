// EventHub.cpp : implementation of CEventHub.
//
#include "stdafx.h"
#include "Infrastructure/EventHub.h"
#include "MdmsMessages.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCriticalSection g_csHub;
static CEventHub*       g_pHub = NULL;

CEventHub::CEventHub()
{
    m_lPublished = 0;
}

CEventHub* CEventHub::Instance()
{
    CSingleLock lock(&g_csHub, TRUE);

    if (g_pHub == NULL)
        g_pHub = new CEventHub;
    return g_pHub;
}

BOOL CEventHub::IsSubscribed(HWND hWnd, int nEventId) const
{
    CSingleLock lock(&m_cs, TRUE);
    int i;

    for (i = 0; i < m_subs.GetSize(); i++)
    {
        if (m_subs[i].hWnd == hWnd && m_subs[i].nEventId == nEventId)
            return TRUE;
    }
    return FALSE;
}

void CEventHub::Subscribe(HWND hWnd, int nEventId)
{
    SEventSubscription sub;

    if (hWnd == NULL || IsSubscribed(hWnd, nEventId))
        return;
    sub.hWnd = hWnd;
    sub.nEventId = nEventId;
    {
        CSingleLock lock(&m_cs, TRUE);
        m_subs.Add(sub);
    }
}

void CEventHub::Unsubscribe(HWND hWnd)
{
    CSingleLock lock(&m_cs, TRUE);
    int i = 0;

    while (i < m_subs.GetSize())
    {
        if (m_subs[i].hWnd == hWnd)
            m_subs.RemoveAt(i);
        else
            i++;
    }
}

void CEventHub::Unsubscribe(HWND hWnd, int nEventId)
{
    CSingleLock lock(&m_cs, TRUE);
    int i = 0;

    while (i < m_subs.GetSize())
    {
        if (m_subs[i].hWnd == hWnd && m_subs[i].nEventId == nEventId)
            m_subs.RemoveAt(i);
        else
            i++;
    }
}

int CEventHub::Publish(int nEventId, long lKey)
{
    CArray<HWND, HWND> targets;
    int nNotified = 0;
    int i;

    {
        CSingleLock lock(&m_cs, TRUE);
        for (i = 0; i < m_subs.GetSize(); i++)
        {
            if (m_subs[i].nEventId == 0 || m_subs[i].nEventId == nEventId)
                targets.Add(m_subs[i].hWnd);
        }
        m_lPublished++;
    }
    for (i = 0; i < targets.GetSize(); i++)
    {
        if (::IsWindow(targets[i]))
        {
            ::PostMessage(targets[i], WM_MDMS_EVENT, (WPARAM)nEventId, (LPARAM)lKey);
            nNotified++;
        }
    }
    return nNotified;
}

int CEventHub::GetSubscriptionCount() const
{
    CSingleLock lock(&m_cs, TRUE);
    return m_subs.GetSize();
}
