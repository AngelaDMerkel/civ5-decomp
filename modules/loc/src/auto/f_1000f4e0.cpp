// c5d-cflags: -/GL
#define CVLOCALIZATION_API __declspec(dllexport)
#include "Localization/Language.h"

namespace Localization {

// The loaded languages: first element, end, and end of storage (f_1000ead0.cpp reads
// the first one).
// src: GUESS (confidence: low)
extern Language* g_pkLanguages_100c5ba4;
// src: GUESS (confidence: low)
extern Language* g_pkLanguagesEnd_100c5ba8;
// src: GUESS (confidence: low)
extern Language* g_pkLanguagesCapacity_100c5bac;

// Destroys every loaded language and frees the array (registered with atexit).
// src: GUESS 0x1000f4e0 (confidence: medium)
void FreeLanguages_1000f4e0()
{
    if (g_pkLanguages_100c5ba4 != 0) {
        Language* pEnd = g_pkLanguagesEnd_100c5ba8;
        for (Language* p = g_pkLanguages_100c5ba4; p != pEnd; ++p) {
            p->~Language();
        }
        operator delete(g_pkLanguages_100c5ba4);
    }
    g_pkLanguages_100c5ba4 = 0;
    g_pkLanguagesEnd_100c5ba8 = 0;
    g_pkLanguagesCapacity_100c5bac = 0;
}

}  // namespace Localization
