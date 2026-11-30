// src: GUESS (confidence: low)
class Selectable_00666450 {
public:
    virtual void Slot00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();
};

// src: GUESS (confidence: low)
class SelectionPanel_00666450 {
public:
    virtual void Slot00();
    virtual void Slot01();
    // src: GUESS (confidence: low)
    virtual Selectable_00666450* AcquireSelection();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    // src: GUESS (confidence: low)
    virtual void Refresh(int iA, int iB);
    virtual void Slot64();
    virtual void Slot65();
    // src: GUESS (confidence: low)
    virtual void ShowSelection(Selectable_00666450* pSelection, bool bExpanded);
    virtual void Slot67();
    // src: GUESS (confidence: low)
    virtual void ShowEmpty();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    // src: GUESS (confidence: low)
    virtual bool IsExpanded();

    // src: GUESS (confidence: low)
    virtual void Update(bool bForceEmpty);
};

// src: GUESS (confidence: low) [0x00666450]
void SelectionPanel_00666450::Update(bool bForceEmpty)
{
    Selectable_00666450* pSelection = AcquireSelection();
    if (pSelection && !bForceEmpty)
    {
        if (IsExpanded())
            ShowSelection(pSelection, true);
        else
            ShowSelection(pSelection, false);
    }
    else
    {
        ShowEmpty();
    }
    Refresh(0, 0);
    if (pSelection)
        pSelection->Release();
}
