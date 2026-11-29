// c5d-review: inline asm; the original loads each argument into the cmpxchg8b registers in argument order, which the intrinsic doesn't
// src: GUESS (confidence: high) [0x0080e8c0]
__int64 AtomicCompareExchange64_0080e8c0(volatile __int64* dest, __int64 exchange, __int64 comparand)
{
    __asm
    {
        mov edi, dest
        mov ebx, dword ptr [exchange]
        mov ecx, dword ptr [exchange + 4]
        mov eax, dword ptr [comparand]
        mov edx, dword ptr [comparand + 4]
        lock cmpxchg8b qword ptr [edi]
    }
}
