// Pops the top entry of an int stack held deep inside a large object;
// returns 0 when the stack is empty.

// src: GUESS (confidence: low)
struct IntStack_00532480
{
    // src: GUESS (confidence: medium)
    bool IsEmpty() const { return m_count == 0; }
    // src: GUESS (confidence: medium)
    int Top() const { return m_data[m_count - 1]; }
    // src: GUESS (confidence: medium)
    void Pop() { --m_count; }

    // src: GUESS (confidence: medium)
    int* m_data;
    // src: GUESS (confidence: medium)
    int m_count;
};

// src: GUESS (confidence: low)
class StackOwner_00532480
{
public:
    // src: GUESS (confidence: medium) [0x00532480]
    int PopStack();

    char m_pad0[0x21e8c];
    // src: GUESS (confidence: low)
    IntStack_00532480 m_stack;
};

int StackOwner_00532480::PopStack()
{
    int value = 0;
    if (!m_stack.IsEmpty())
    {
        value = m_stack.Top();
        m_stack.Pop();
    }
    return value;
}
