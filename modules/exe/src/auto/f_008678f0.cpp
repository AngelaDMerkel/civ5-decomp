// src: GUESS (confidence: low) [0x008678f0]

struct ActionItem_008678f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool Check(int arg);
    virtual int GetB();
    virtual int GetA();
};

struct ActionMgr_008678f0 {
    char pad00[0x14];
    ActionItem_008678f0** vec1Begin;
    ActionItem_008678f0** vec1End;
    char pad1c[0xc];
    ActionItem_008678f0** vec2Begin;
    ActionItem_008678f0** vec2End;

    int __thiscall FindAction(int arg);
};

int __thiscall ActionMgr_008678f0::FindAction(int arg) {
    for (ActionItem_008678f0** it = vec1Begin; it != vec1End; ++it) {
        if ((*it)->Check(arg)) {
            return (*it)->GetA();
        }
    }
    for (ActionItem_008678f0** it = vec2Begin; it != vec2End; ++it) {
        if (!(*it)->Check(arg)) {
            return (*it)->GetB();
        }
    }
    return -1;
}
