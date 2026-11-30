// src: GUESS (confidence: low)
struct Extent_005d63d0 {
    int m_iWidth;
    int m_iHeight;
};

// src: GUESS (confidence: low)
struct ISizedObject_005d63d0 {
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
    // src: GUESS (confidence: low)
    virtual Extent_005d63d0 __stdcall GetExtent() = 0;
};

// src: GUESS (confidence: low)
struct ExtentCache_005d63d0 {
    unsigned char m_pad0[0x1274];
    // src: GUESS (confidence: low)
    Extent_005d63d0 m_kExtent;  // +0x1274

    void SetFrom(ISizedObject_005d63d0* pObject);
};

// src: GUESS (confidence: low) [0x005d63d0]
void ExtentCache_005d63d0::SetFrom(ISizedObject_005d63d0* pObject)
{
    if (pObject != 0)
    {
        m_kExtent = pObject->GetExtent();
    }
    else
    {
        m_kExtent.m_iWidth = -1;
        m_kExtent.m_iHeight = -1;
    }
}
