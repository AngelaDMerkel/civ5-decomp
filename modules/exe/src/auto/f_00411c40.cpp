// c5d-cflags: +/Oy-
// c5d-review: inline asm; the original does the atomic add with lock xadd in an __asm block (frame pointer, result spilled to the stack)
// src: GUESS (confidence: low)
struct Counted_00411c40
{
    char m_pad[0x138];
    // src: GUESS (confidence: low)
    long m_refs;
};

// src: GUESS (confidence: low)
struct Handle_00411c40
{
    char m_pad0[0x3d];
    // src: GUESS (confidence: low)
    bool m_released;
    char m_pad1[0x4c - 0x3e];
    // src: GUESS (confidence: low)
    Counted_00411c40* m_target;
};

// src: GUESS (confidence: low) [0x00411c40]
void RetainHandle_00411c40(Handle_00411c40* handle)
{
    if (handle)
    {
        handle->m_released = false;
        volatile long* refs = &handle->m_target->m_refs;
        long previous;
        __asm
        {
            mov edx, refs
            mov eax, 1
            lock xadd dword ptr [edx], eax
            mov previous, eax
        }
    }
}
