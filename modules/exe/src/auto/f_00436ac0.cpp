#include "SteamApi.h"

// src: GUESS (confidence: low)
class FILogFile
{
public:
    virtual void v00();
    // src: GUESS (confidence: low)
    virtual void Msg(const char* fmt, ...);
};

// src: GUESS (confidence: low) [0x00444930]
struct Logger444930 {
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual FILogFile* openLog(const char* name, int a2, int a3) = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual bool isEnabled() = 0;
};

// src: GUESS (confidence: low) [0x00444930]
extern Logger444930* g_netLogger;

// src: SDK
class ISteamGameServer
{
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    // src: SDK
    virtual bool BSecure() = 0;
    // src: SDK
    virtual CSteamID GetSteamID() = 0;
};

// src: SDK
extern "C" __declspec(dllimport) ISteamGameServer* SteamGameServer();

// src: SDK
struct GSPolicyResponse_t
{
    unsigned char m_bSecure;
};

// src: GUESS (confidence: low)
static inline FILogFile* GetNetConnectionLog_00436ac0()
{
    Logger444930* logger = g_netLogger;
    if (logger && logger->isEnabled())
        return logger->openLog("net_connection_debug.log", 0, 0);
    return 0;
}

// src: GUESS (confidence: low)
class NetSteamServer_00436ac0
{
public:
    void OnPolicyResponse(GSPolicyResponse_t* pResponse);
};

// src: GUESS (confidence: low) [0x00436ac0]
void NetSteamServer_00436ac0::OnPolicyResponse(GSPolicyResponse_t* pResponse)
{
    FILogFile* pLog = GetNetConnectionLog_00436ac0();
    if (pLog)
    {
        pLog->Msg("STEAM: Server policy response received from Steam.");
        if (SteamGameServer()->BSecure())
            pLog->Msg("STEAM: Server is VAC secure.");
        CSteamID id = SteamGameServer()->GetSteamID();
        GetNetConnectionLog_00436ac0()->Msg("STEAM: Server SteamID = %u:%u:%u", id.m_steamid.m_comp.m_unAccountID,
                                            id.GetUnAccountInstance(), id.GetEAccountType());
    }
}
