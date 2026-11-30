// c5d-cflags: -/O2 +/O1 +/Oy- +/hotpatch
// Bounds-checked element access for a growable array of 4-byte items: an index
// outside [0, size) raises a noncontinuable array-bounds exception, the way ATL's
// CSimpleArray::operator[] does.
#include <windows.h>

// src: GUESS (confidence: medium)
inline __declspec(noreturn) void RaiseNoncontinuable_0088ab88(DWORD code)
{
    RaiseException(code, EXCEPTION_NONCONTINUABLE, 0, 0);
}

// src: GUESS (confidence: low)
class CheckedArray_0088ab88
{
public:
    // src: GUESS (confidence: medium)
    int* m_data;
    // src: GUESS (confidence: medium)
    int m_size;

    // src: GUESS (confidence: medium) [0x0088ab88]
    int& At(int index);
};

int& CheckedArray_0088ab88::At(int index)
{
    if (index < 0 || index >= m_size)
        RaiseNoncontinuable_0088ab88(EXCEPTION_ARRAY_BOUNDS_EXCEEDED);
    return m_data[index];
}
