// c5d-cflags: -/EHsc
#include "Unk_009cb558.h"

// src: GUESS (confidence: low) [0x00853900]
void Unk_009cb558::VisitItems(const ItemList_009cb558* items, RefPtr_009cb558<RefCounted_009cb558> owner,
                              int context, unsigned int flags)
{
    if (flags & 0x10)
    {
        for (int i = 0; i < items->m_count; ++i)
            VisitItem(items->m_items[i], flags, context);
    }
}
