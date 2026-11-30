// Steps an iterator along a linked list stored in an array, then prefetches the
// element after the new position.

#include <xmmintrin.h>

// src: GUESS (confidence: low)
struct ListNode_005c8500 {
    int m_next;
    char m_body[0x4ac];
};

// src: GUESS (confidence: low)
struct ListItem_005c8500 {
    char m_data[0x4b8];
};

// src: GUESS (confidence: low)
struct LinkedArray_005c8500 {
    int m_00;
    int m_04;
    ListNode_005c8500* m_nodes;
    int m_0c;
    int m_10;
    int m_14;
    int m_head;
};

// src: GUESS (confidence: low)
template <class T>
inline void PrefetchObject_005c8500(const T* object)
{
    const char* p = (const char*)object;
    for (unsigned int i = 0; i < (sizeof(T) + 63) / 64; ++i)
    {
        _mm_prefetch(p, _MM_HINT_T0);
        p += 64;
    }
}

// src: GUESS (confidence: low)
struct LinkedArrayIter_005c8500 {
    LinkedArray_005c8500* m_list;
    int m_index;

    LinkedArrayIter_005c8500& operator++();
};

// src: GUESS (confidence: low) [0x005c8500]
LinkedArrayIter_005c8500& LinkedArrayIter_005c8500::operator++()
{
    if (m_index == 0xfffffff)
        m_index = m_list->m_head;
    else
        m_index = m_list->m_nodes[m_index].m_next;
    if (m_index != 0xfffffff)
    {
        int next = m_list->m_nodes[m_index].m_next;
        if (next != 0xfffffff)
            PrefetchObject_005c8500((const ListItem_005c8500*)m_list->m_nodes + next);
    }
    return *this;
}
