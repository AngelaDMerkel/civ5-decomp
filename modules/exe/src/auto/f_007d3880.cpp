#include <vector>

// src: GUESS (confidence: low) [0x00432250]
class Lobby_00432250
{
public:
    // src: GUESS (confidence: low) [0x00444870]
    int GetPlayerCount() const;
    // src: GUESS (confidence: low) [0x00431f90]
    int* GetSlot(int slot);
    // src: GUESS (confidence: low) [0x00431ff0]
    bool AreChildrenReady() const;

    char m_pad00[8];
    int m_localSlot;
};

// src: GUESS (confidence: low) [0x007d3130]
class Session_007d3130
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
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void SetTimeout(float seconds);
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual Lobby_00432250* GetLobby();
};

// src: GUESS (confidence: low) [0x007d3880]
class Host_005e88c0
{
public:
    // src: GUESS (confidence: low) [0x007d3880]
    bool AreAllSlotsReady();

    bool IsSlotFlagged(unsigned int slot) const
    {
        return slot <= 63 && m_slotReady[slot];
    }

    Session_007d3130* m_callee;
    char m_pad004[0x1cc - 0x004];
    bool m_slotReady[64];
};

bool Host_005e88c0::AreAllSlotsReady()
{
    if (!m_callee->GetLobby()->AreChildrenReady())
        return false;
    for (int i = 0; i < 64; ++i)
    {
        if (m_callee && m_callee->GetLobby() && m_callee->GetLobby()->GetSlot(i))
        {
            if (!IsSlotFlagged(i))
                return false;
        }
    }
    return true;
}
