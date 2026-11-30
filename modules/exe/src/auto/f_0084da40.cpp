// Looks up an entry by the owner's 16-bit index; null when the index is out of range.
#include "Ref_0084da40.h"

void* Ref_0084da40::GetEntry() {
    int iIndex = m_sIndex;
    std::vector<Entry_0084da40*>& entries = m_pTable->m_entries;
    if (!IsValidIndex_0084da40(entries, iIndex))
        return 0;
    return entries[iIndex];
}
