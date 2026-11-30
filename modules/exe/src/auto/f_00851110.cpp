// Hands an item to the listener (slot 5) when its field at 0x18 is set.
#include "Dispatcher_008510e0.h"

// src: GUESS (confidence: low)
static inline bool IsSendable_00851110(const Item_00851110* pItem) {
    return pItem != 0 && pItem->m_i18 != 0;
}

bool Dispatcher_008510e0::Send2(Item_00851110* pItem) {
    if (!IsSendable_00851110(pItem))
        return false;
    m_pListener->OnItem_14(pItem);
    return true;
}
