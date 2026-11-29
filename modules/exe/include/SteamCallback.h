// The Steamworks SDK's callback registration helper, as the exe links it (steam_api.dll).
// Written from the SDK's documented shape; no SDK code is copied.
#pragma once

// src: LIB
class CCallbackBase {
public:
    // src: LIB
    enum { k_ECallbackFlagsRegistered = 0x01, k_ECallbackFlagsGameServer = 0x02 };

    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, unsigned __int64 hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

protected:
    // src: LIB
    unsigned char m_nCallbackFlags;   // +0x04
    // src: LIB
    int m_iCallback;                  // +0x08
};

// src: LIB
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase* pCallback, int iCallback);
// src: LIB
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(CCallbackBase* pCallback);

// src: LIB
template<class T, class P, bool bGameServer>
class CCallback : protected CCallbackBase {
public:
    typedef void (T::*func_t)(P*);

    // src: LIB
    void Register(T* pObj, func_t func)
    {
        if (!pObj || !func) {
            return;
        }
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered) {
            Unregister();
        }
        if (bGameServer) {
            m_nCallbackFlags |= k_ECallbackFlagsGameServer;
        }
        m_pObj = pObj;
        m_Func = func;
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }

    // src: LIB
    void Unregister()
    {
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered) {
            SteamAPI_UnregisterCallback(this);
        }
    }

private:
    virtual void Run(void* pvParam) { (m_pObj->*m_Func)((P*)pvParam); }
    virtual void Run(void* pvParam, bool, unsigned __int64) { (m_pObj->*m_Func)((P*)pvParam); }
    virtual int GetCallbackSizeBytes() { return sizeof(P); }

    // src: LIB
    T* m_pObj;                        // +0x0c
    // src: LIB
    func_t m_Func;                    // +0x10
};

// The friends-interface callbacks the exe registers for.
// src: LIB
struct GameOverlayActivated_t { enum { k_iCallback = 331 }; unsigned char m_bActive; };
// src: LIB
struct GameServerChangeRequested_t { enum { k_iCallback = 332 }; char m_rgchServer[64]; char m_rgchPassword[64]; };
// src: LIB
struct GameLobbyJoinRequested_t { enum { k_iCallback = 333 }; unsigned __int64 m_steamIDLobby; unsigned __int64 m_steamIDFriend; };

// The object that owns the friends-overlay callbacks. It has more than one base, so its
// member function pointers are 8 bytes.
// src: GUESS (confidence: low)
struct BaseA_00493d10 { int m_a; };
// src: GUESS (confidence: low)
struct BaseB_00493d10 { int m_b; };
// src: GUESS (confidence: low)
class SteamOverlayListener_00493d10 : public BaseA_00493d10, public BaseB_00493d10 {
};
