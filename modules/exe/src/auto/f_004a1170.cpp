#include "SteamApi.h"

// src: GUESS (confidence: low)
class SteamStatsSync_004a1170
{
public:
    // src: GUESS (confidence: medium) [0x004a1170]
    void Update();

    char m_pad0[0x5c];
    // src: GUESS (confidence: medium)
    bool m_requestPending;
    // src: GUESS (confidence: medium)
    bool m_storePending;
    // src: GUESS (confidence: low)
    bool m_statsReady;
};

void SteamStatsSync_004a1170::Update()
{
    ISteamUserStats* stats = SteamUserStats();
    if (!stats)
        return;
    if (m_requestPending)
    {
        ISteamUser* user = SteamUser();
        if (user && user->BLoggedOn())
            m_requestPending = !stats->RequestCurrentStats();
    }
    if (m_statsReady && m_storePending)
        m_storePending = !stats->StoreStats();
}
