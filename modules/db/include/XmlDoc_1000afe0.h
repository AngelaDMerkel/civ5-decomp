#pragma once
// c5d-vtable: 0x10079760

// Layout of the XML document wrapper and the arena it owns. Matches the
// definitions in src/auto/f_1000afe0.cpp (dtor) and f_10008660.cpp (Reset).

// src: GUESS (confidence: low)
class ArenaPool_10008660 {
public:
    // src: GUESS 0x10008660 (confidence: medium)
    void Reset();

    ArenaPool_10008660()
    {
        Chunk* first = &m_base;
        m_head = first;
        m_remaining = 0x10000;
        first->cursor = (char*)(first + 1);
        first->next = 0;
        m_pad = 0;
        m_pFree = 0;
    }

    // src: GUESS (confidence: low)
    struct Chunk {
        Chunk* next;
        char* cursor;
    };

    // src: GUESS (confidence: low)
    Chunk* m_head;             // +0x00
    unsigned int m_remaining;  // +0x04
    Chunk m_base;              // +0x08
    char m_buf[0x10000];       // +0x10..+0x1000f
    int m_pad;                 // +0x10010
    void (*m_pFree)(void*);    // +0x10014
};

// src: GUESS (confidence: low)
struct XmlDocNodeA_1000afe0;
// src: GUESS (confidence: low)
struct XmlDocNodeB_1000afe0;

// src: GUESS (confidence: low)
struct ArenaData_1000afe0
{
    ArenaData_1000afe0()
        : m_00(0), m_04(0), m_10(0), m_14(0), m_headA(0), m_headB(0)
    {
    }

    int m_00;                          // +0x00
    int m_04;                          // +0x04
    int m_pad08[2];
    int m_10;                          // +0x10
    int m_14;                          // +0x14
    // src: GUESS (confidence: low)
    XmlDocNodeA_1000afe0* m_headA;     // +0x18
    int m_pad1c;
    // src: GUESS (confidence: low)
    XmlDocNodeB_1000afe0* m_headB;     // +0x20
    int m_pad24[3];
    ArenaPool_10008660 m_pool;         // +0x30
};

// src: GUESS (confidence: low)
struct XmlDoc_1000afe0
{
    // src: GUESS (confidence: medium) [0x1000a380]
    XmlDoc_1000afe0();
    // Slot 0 of the vtable: its scalar deleting destructor is at 0x1000b150.
    // src: GUESS (confidence: high) [0x1000afe0]
    virtual ~XmlDoc_1000afe0();

    ArenaData_1000afe0* m_data;        // +0x04
};
