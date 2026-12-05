// c5d-cflags: -/GL
#include <vector>

// src: GUESS (confidence: low)
class FlagOwner_0066b870
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62();
    // src: GUESS (confidence: low)
    virtual void OnFlagCleared(int index, bool notify);   // +0xfc

    void ClearFlags(bool keep);

private:
    char m_pad04[0x1a0 - 4];
    // src: GUESS (confidence: low)
    std::vector<bool> m_flags;  // +0x1a0
};

// src: GUESS (confidence: low) [0x0066b870]
void FlagOwner_0066b870::ClearFlags(bool keep)
{
    if (keep)
        return;
    for (unsigned int i = 0; i < m_flags.size(); ++i)
    {
        if (m_flags[i])
            OnFlagCleared(i, true);
        m_flags[i] = false;
    }
}
