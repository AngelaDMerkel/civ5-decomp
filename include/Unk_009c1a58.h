#pragma once
// c5d-vtable: 0x009c1a58
// An object that holds a Steam lobby id.

#include "SteamApi.h"

// src: GUESS (confidence: low)
class Unk_009c1a58
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    // src: GUESS (confidence: medium) [0x0042be00]
    virtual int GetLobbyMemberLimit();

    char m_pad08[0x30 - 8];
    // src: GUESS (confidence: medium)
    CSteamID m_lobbyId;   // +0x30
};
