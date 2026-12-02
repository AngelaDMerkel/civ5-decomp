// src: GUESS (confidence: low)
struct InputState_00699110
{
    int m_00;
};

// src: GUESS (confidence: low)
struct GlobalState_0055bbf0
{
    char m_pad0[0x654];
    // src: GUESS (confidence: low)
    InputState_00699110 m_input;   // +0x654
};

// src: GUESS (confidence: low) [0x02c5941c]
extern GlobalState_0055bbf0* g_pState_0055bbf0;

// src: GUESS (confidence: low)
class InputControl_00699110
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    // src: GUESS (confidence: low)
    virtual bool HandleInput(InputState_00699110* input, int param);

    bool FilterMessage(unsigned int message, int param);

    char m_pad4[0x40 - 4];
    // src: GUESS (confidence: low)
    unsigned int m_inputFlags;   // +0x40
};

// Forwards mouse messages to HandleInput when the control accepts that kind:
// flag 0x400 buttons, 0x800 movement, 0x1000 the wheel.
// src: GUESS (confidence: low)
bool InputControl_00699110::FilterMessage(unsigned int message, int param)
{
    unsigned int flags = m_inputFlags;
    if (flags & 0x1c00)
    {
        if (flags & 0x400)
        {
            if ((message >= 0x201 && message <= 0x209) || message == 0x247 || message == 0x246)
                return HandleInput(&g_pState_0055bbf0->m_input, param);
        }
        if (flags & 0x800)
        {
            if (message == 0x200 || message == 0x245 || message == 0x247 || message == 0x246)
                return HandleInput(&g_pState_0055bbf0->m_input, param);
        }
        if (flags & 0x1000)
        {
            if (message == 0x20a)
                return HandleInput(&g_pState_0055bbf0->m_input, param);
        }
    }
    return false;
}
