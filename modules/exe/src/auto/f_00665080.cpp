// CvUserInterfaceImpl, virtual slot 61: sets the flag at +0x1bd and, when it changes,
// marks two parts of the interface dirty.

// src: SDK
class CvUserInterfaceImpl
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
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    // src: GUESS (confidence: low)
    virtual bool GetFlag_1bd();
    // src: GUESS (confidence: medium) [0x00665080]
    virtual void SetFlag_1bd(bool value);
    virtual void v62();
    // src: GUESS (confidence: medium)
    virtual void SetDirty(int part, bool dirty);

    char m_pad004[0x1bd - 4];
    // src: GUESS (confidence: low)
    bool m_flag1bd;   // +0x1bd
};

void CvUserInterfaceImpl::SetFlag_1bd(bool value)
{
    if (GetFlag_1bd() != value)
    {
        m_flag1bd = value;
        SetDirty(2, true);
        SetDirty(0x12, true);
    }
}
