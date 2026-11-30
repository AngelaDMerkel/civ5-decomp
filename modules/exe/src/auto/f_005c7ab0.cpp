#include "EntryList_005c7a50.h"

int EntryList_005c7a50::GetTotal0c() const
{
    int total = 0;
    for (unsigned int i = 0; i < m_iCount; i++)
        total += m_pEntries[i].m_iValue0c;
    return total;
}
