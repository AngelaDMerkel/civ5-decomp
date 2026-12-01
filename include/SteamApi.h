#pragma once
// The parts of the Steamworks API the exe calls, declared by hand.

// A Steam ID: account id in the low 32 bits, then a 20-bit instance, a 4-bit account type
// and an 8-bit universe.
// src: SDK
class CSteamID
{
public:
    // src: SDK
    unsigned int GetUnAccountInstance() const { return m_steamid.m_comp.m_unAccountInstance; }
    // src: SDK
    int GetEAccountType() const { return m_steamid.m_comp.m_EAccountType; }
    // A chat id with the lobby instance flag.
    // src: SDK
    bool IsLobby() const
    {
        return GetEAccountType() == 8 && (GetUnAccountInstance() & 0x40000) != 0;
    }

    // src: SDK
    union SteamID_t
    {
        // src: SDK
        struct SteamIDComponent_t
        {
            unsigned int m_unAccountID : 32;
            unsigned int m_unAccountInstance : 20;
            unsigned int m_EAccountType : 4;
            unsigned int m_EUniverse : 8;
        } m_comp;
        unsigned __int64 m_unAll64Bits;
    } m_steamid;
};

// src: SDK
class ISteamMatchmaking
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
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    // src: SDK
    virtual int GetLobbyMemberLimit(CSteamID steamIDLobby) = 0;
};

// src: SDK
extern "C" __declspec(dllimport) ISteamMatchmaking* SteamMatchmaking();

// src: SDK
enum ENotificationPosition
{
    k_EPositionTopLeft = 0,
    k_EPositionTopRight = 1,
    k_EPositionBottomLeft = 2,
    k_EPositionBottomRight = 3
};

// src: SDK
class ISteamUtils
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
    virtual void v09() = 0;
    // src: SDK
    virtual void SetOverlayNotificationPosition(ENotificationPosition eNotificationPosition) = 0;
};

// src: SDK
extern "C" __declspec(dllimport) ISteamUtils* SteamUtils();

// src: SDK
class ISteamUser
{
public:
    virtual void v00() = 0;
    // src: SDK
    virtual bool BLoggedOn() = 0;
};

// src: SDK
extern "C" __declspec(dllimport) ISteamUser* SteamUser();

// src: SDK
class ISteamUserStats
{
public:
    // src: SDK
    virtual bool RequestCurrentStats() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    // src: SDK
    virtual bool StoreStats() = 0;
};

// src: SDK
extern "C" __declspec(dllimport) ISteamUserStats* SteamUserStats();
