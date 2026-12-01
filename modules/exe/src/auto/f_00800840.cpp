// c5d-cflags: -/O2 -/Ob1 +/Od

// src: GUESS (confidence: low)
struct ListNode_00800840
{
    ListNode_00800840* m_next;
    char m_pad04[0x12c];
    void* m_data; // +0x130
};

// src: GUESS (confidence: low)
struct List_00800840
{
    char m_pad000[0x124];
    ListNode_00800840* m_head;    // +0x124
    int m_128;
    ListNode_00800840* m_cursor;  // +0x12c
};

// src: GUESS (confidence: low)
struct Context_00800840
{
    char m_pad00[0x44];
    List_00800840* m_list; // +0x44
};

// src: GUESS (confidence: low) [0x060289c0]
extern void* g_items_00800840[];

// src: GUESS (confidence: low) [0x00800840]
void CollectItems_00800840(Context_00800840* ctx, int* count, void*** out)
{
    void* item = 0;
    *count = 0;
    ctx->m_list->m_cursor = ctx->m_list->m_head;
    while ((item = (ctx->m_list->m_cursor ? ctx->m_list->m_cursor->m_data : 0)) != 0)
    {
        ctx->m_list->m_cursor = ctx->m_list->m_cursor->m_next;
        g_items_00800840[*count] = item;
        *count = *count + 1;
    }
    *out = g_items_00800840;
}
