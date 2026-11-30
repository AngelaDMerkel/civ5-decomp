// src: GUESS (confidence: low)
struct ResourceSlot_008233a0 {
    // src: GUESS (confidence: low)
    void* m_pResource;   // +0x000
    unsigned char m_pad4[0x398 - 4];
};

// src: GUESS (confidence: low)
extern ResourceSlot_008233a0 g_akResourceSlots_008233a0[];

// src: GUESS (confidence: low)
struct ResourcePair_008233a0 {
    unsigned char m_pad0[0x10];
    // src: GUESS (confidence: low)
    int m_iSecond;   // +0x10
    // src: GUESS (confidence: low)
    int m_iFirst;    // +0x14
};

// src: GUESS (confidence: low)
struct IDevice_008233a0 {
    virtual void __stdcall Slot00() = 0;
    virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0;
    virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0;
    virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0;
    virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0;
    virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0;
    virtual void __stdcall Slot11() = 0;
    virtual void __stdcall Slot12() = 0;
    virtual void __stdcall Slot13() = 0;
    virtual void __stdcall Slot14() = 0;
    virtual void __stdcall Slot15() = 0;
    virtual void __stdcall Slot16() = 0;
    virtual void __stdcall Slot17() = 0;
    virtual void __stdcall Slot18() = 0;
    virtual void __stdcall Slot19() = 0;
    virtual void __stdcall Slot20() = 0;
    virtual void __stdcall Slot21() = 0;
    virtual void __stdcall Slot22() = 0;
    virtual void __stdcall Slot23() = 0;
    virtual void __stdcall Slot24() = 0;
    virtual void __stdcall Slot25() = 0;
    virtual void __stdcall Slot26() = 0;
    virtual void __stdcall Slot27() = 0;
    virtual void __stdcall Slot28() = 0;
    virtual void __stdcall Slot29() = 0;
    virtual void __stdcall Slot30() = 0;
    virtual void __stdcall Slot31() = 0;
    virtual void __stdcall Slot32() = 0;
    virtual void __stdcall Slot33() = 0;
    virtual void __stdcall Slot34() = 0;
    virtual void __stdcall Slot35() = 0;
    virtual void __stdcall Slot36() = 0;
    virtual void __stdcall Slot37() = 0;
    virtual void __stdcall Slot38() = 0;
    virtual void __stdcall Slot39() = 0;
    virtual void __stdcall Slot40() = 0;
    virtual void __stdcall Slot41() = 0;
    virtual void __stdcall Slot42() = 0;
    virtual void __stdcall Slot43() = 0;
    virtual void __stdcall Slot44() = 0;
    virtual void __stdcall Slot45() = 0;
    virtual void __stdcall Slot46() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Bind(void* pFirst, void* pSecond) = 0;
};

// src: GUESS (confidence: low) [0x008233a0]
void __stdcall BindPair_008233a0(IDevice_008233a0* pDevice, const ResourcePair_008233a0* pPair)
{
    pDevice->Bind(g_akResourceSlots_008233a0[pPair->m_iFirst].m_pResource, g_akResourceSlots_008233a0[pPair->m_iSecond].m_pResource);
}
