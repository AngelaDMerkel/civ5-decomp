// Dispatches through a per-kind handler table: the first byte of the object's
// descriptor selects a 0x34-byte table entry whose handler receives the object.

// src: GUESS (confidence: low)
struct UnkDispatchObject_009189d0;

// src: GUESS (confidence: low)
typedef int (*UnkDispatchHandler)(UnkDispatchObject_009189d0*);

// src: GUESS (confidence: low)
struct UnkDispatchEntry_009189d0
{
    // src: GUESS (confidence: low)
    UnkDispatchHandler m_handler;
    // src: GUESS (confidence: low)
    char m_pad[0x30];
};

// src: GUESS (confidence: low) [0x00b48344]
extern UnkDispatchEntry_009189d0 g_unkDispatchTable_00b48344[];

// src: GUESS (confidence: low)
struct UnkDispatchObject_009189d0
{
    // src: GUESS (confidence: low)
    int m_unk0;
    // src: GUESS (confidence: medium)
    unsigned char* m_kind;

    // src: GUESS (confidence: low) [0x009189d0]
    int Dispatch();
};

int UnkDispatchObject_009189d0::Dispatch()
{
    int kind = *m_kind;
    return g_unkDispatchTable_00b48344[kind].m_handler(this);
}
