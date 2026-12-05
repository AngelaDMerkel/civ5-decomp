#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d2c20]
struct NetPlayerSlot_007d2c20
{
    char m_pad0[0x14];
    int m_value;

    bool Matches() const;
};

// src: GUESS (confidence: low) [0x007d2c20]
bool NetPlayerSlot_007d2c20::Matches() const
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    bool result = m_value == game->GetValue14();
    game->Release();
    return result;
}
