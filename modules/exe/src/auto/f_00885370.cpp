// src: GUESS (confidence: medium) [0x00885370]
struct Obj_00885370
{
    virtual void V00();
    // 0x04..0xEC
    virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual bool VF0(int arg);
    virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100();
    virtual bool V104();
    virtual void V108();
    virtual bool V10C();
    virtual void V110();
    virtual bool V114();
    virtual void V118();
    virtual bool V11C();

    int m_f4;
    int m_f8;
    int m_fc;
    int m_f10;

    bool Init(int arg);
};

// src: GUESS (confidence: medium) [0x00885370]
bool Obj_00885370::Init(int arg)
{
    m_f4 = 0;
    m_f8 = 0;
    m_fc = 0;
    m_f10 = 0;
    if (VF0(arg) && V104() && V114() && V10C() && V11C())
        return true;
    return false;
}
