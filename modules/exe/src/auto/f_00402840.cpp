// c5d-review: inline asm; TBB 2.x's ia32 Windows atomics (__TBB_machine_AND, fetch-and-add) are
// written that way in TBB itself, and the operands round-trip through the stack as a result.
// tbb::spin_rw_mutex::scoped_lock::~scoped_lock (inlined release): drops the writer bits or one reader reference.

namespace tbb {

// src: LIB (TBB __TBB_machine_and)
inline void MachineAnd_00402840(volatile void* operand, long value)
{
    __asm
    {
        mov eax, value
        mov edx, operand
        lock and [edx], eax
    }
}

// src: LIB (TBB __TBB_machine_fetchadd4)
inline long MachineFetchAdd4_00402840(volatile void* location, long addend)
{
    long result;
    volatile long* p = (long*)location;
    __asm
    {
        mov edx, p
        mov eax, addend
        lock xadd [edx], eax
        mov result, eax
    }
    return result;
}

// src: LIB
class spin_rw_mutex
{
public:
    // src: LIB
    typedef long state_t;
    // src: LIB
    static const state_t WRITER = 1;
    // src: LIB
    static const state_t WRITER_PENDING = 2;
    // src: LIB
    static const state_t READERS = ~(WRITER | WRITER_PENDING);
    // src: LIB
    static const state_t ONE_READER = 4;

    // src: LIB
    class scoped_lock
    {
    public:
        // src: LIB [0x00402840]
        ~scoped_lock();

        // src: LIB
        void release()
        {
            spin_rw_mutex* m = mutex;
            mutex = 0;
            if (is_writer)
                MachineAnd_00402840(&m->state, READERS);
            else
                MachineFetchAdd4_00402840(&m->state, -ONE_READER);
        }

        // src: LIB
        spin_rw_mutex* mutex;   // +0x00
        // src: LIB
        bool is_writer;         // +0x04
    };

    // src: LIB
    volatile state_t state;
};

spin_rw_mutex::scoped_lock::~scoped_lock()
{
    if (mutex != 0)
        release();
}

}  // namespace tbb
