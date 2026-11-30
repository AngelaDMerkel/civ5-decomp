// Hands an item to the listener (slot 4) when it has a positive count.
#include "Dispatcher_008510e0.h"

// src: GUESS (confidence: low)
static inline bool IsSendable_008510e0(const Item_008510e0* pItem) {
    return pItem != 0 && pItem->m_iCount > 0;
}

bool Dispatcher_008510e0::Send(Item_008510e0* pItem) {
    if (!IsSendable_008510e0(pItem))
        return false;
    m_pListener->OnItem_10(pItem);
    return true;
}
