// c5d-review: the compare-exchange is inline asm; the original's lock cmpxchg works on stack copies of its operands, the way MSVC compiles an __asm block
#include <windows.h>

// src: GUESS (confidence: low)
class SpinLock_00401850;

// src: GUESS (confidence: low) [0x00b420cc]
extern void (*g_pfnOnLock_00b420cc)(SpinLock_00401850* lock);

// src: GUESS (confidence: low)
class SpinLock_00401850
{
public:
    // src: GUESS (confidence: low) [0x00401850]
    bool TryLock();

    volatile LONG m_lState;
};

bool SpinLock_00401850::TryLock()
{
    LONG state = m_lState;
    if ((state & ~2) == 0) {
        volatile LONG* dest = &m_lState;
        LONG previous;
        __asm {
            mov edx, dest
            mov ecx, 1
            mov eax, state
            lock cmpxchg [edx], ecx
            mov previous, eax
        }
        if (previous == state) {
            if (g_pfnOnLock_00b420cc)
                g_pfnOnLock_00b420cc(this);
            return true;
        }
    }
    return false;
}
