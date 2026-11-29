#define CVLOCALIZATION_API __declspec(dllexport)
#include "Localization/Language.h"

// ICU's (pointer, length) view of a UTF-8 string.
// src: LIB
struct StringPiece_10002060 {
    const char* m_ptr;
    int m_length;
};

// The collator interface as far as Compare uses it.
// src: GUESS (confidence: low)
class Collator_10002060 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    // src: LIB (ICU 4.4 Collator::compareUTF8)
    virtual int compareUTF8(const StringPiece_10002060& source, const StringPiece_10002060& target, int& status) const;
};

namespace Localization {

// src: EXE [0x10002060]
bool Language::Compare(const char* szStr1, unsigned int uiLen1, const char* szStr2, unsigned int uiLen2, int& riResult) const
{
    if (m_pkCollator != 0) {
        int iStatus = 0;
        StringPiece_10002060 kStr2 = { szStr2, (int)uiLen2 };
        StringPiece_10002060 kStr1 = { szStr1, (int)uiLen1 };
        int iResult = ((const Collator_10002060*)m_pkCollator)->compareUTF8(kStr1, kStr2, iStatus);
        if (iStatus <= 0) {
            riResult = iResult;
            return true;
        }
    }
    return false;
}

}  // namespace Localization
