#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// src: GUESS (confidence: low) [0x005d10c0]
class NetSession_005d10c0
{
public:
    // src: GUESS (confidence: low) [0x005d10c0]
    void Post(int value);
};

// src: GUESS (confidence: low) [0x02895c48]
struct Slot_007d27a0
{
    void (*fn)(void*, void*);
    NetSession_005d10c0* session;
    char pad[0x600 - 8];
};

// src: GUESS (confidence: low) [0x02895780]
extern int g_Idx_0053c4c0;
// src: GUESS (confidence: low) [0x02895c48]
extern Slot_007d27a0 g_Slots_007d27a0[];

// src: GUESS (confidence: low) [0x00b4a410]
struct SpinLock_00b4a410
{
    SpinLock_00b4a410() : m_lock(0) {}
    void Lock()
    {
        while (InterlockedCompareExchange(&m_lock, 1, 0) != 0)
        {
        }
    }
    void Unlock() { m_lock = 0; }

    volatile LONG m_lock;
};

// src: GUESS (confidence: low) [0x00b4a410]
inline SpinLock_00b4a410& GetNetSessionLock_00b4a410()
{
    static SpinLock_00b4a410 s_lock;
    return s_lock;
}

// src: GUESS (confidence: low) [0x007d27a0]
void PostNetSession_007d27a0(int value)
{
    SpinLock_00b4a410& lock = GetNetSessionLock_00b4a410();
    lock.Lock();
    g_Slots_007d27a0[g_Idx_0053c4c0].session->Post(value);
    lock.Unlock();
}
