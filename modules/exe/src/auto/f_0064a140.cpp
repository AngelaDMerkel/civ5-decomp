#include <memory>

// src: GUESS (confidence: low)
struct Value_0064a140
{
    int m_value;
};

// src: GUESS (confidence: low) [0x0064a140]
Value_0064a140* __stdcall UninitializedCopy_0064a140(const Value_0064a140* first, const Value_0064a140* last, Value_0064a140* dest)
{
    return std::uninitialized_copy(first, last, dest);
}
