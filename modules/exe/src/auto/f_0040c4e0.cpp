// c5d-cflags: +/Oy-
#include <string.h>
#include <list>

// src: GUESS (confidence: low)
struct FixedName_0040c4e0
{
    char m_sz[0x104];
};

// Looks for two names in the list that are equal ignoring case; reports code 2 if so.
// src: GUESS (confidence: medium) [0x0040c4e0]
bool __stdcall HasDuplicateName_0040c4e0(const std::list<FixedName_0040c4e0>* names, int* error)
{
    for (std::list<FixedName_0040c4e0>::const_iterator i = names->begin(); i != names->end(); ++i)
    {
        std::list<FixedName_0040c4e0>::const_iterator j = i;
        for (++j; j != names->end(); ++j)
        {
            if (_stricmp(i->m_sz, j->m_sz) == 0)
            {
                *error = 2;
                return true;
            }
        }
    }
    return false;
}
