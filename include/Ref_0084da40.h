#pragma once
#include <vector>

// A reference into a table's entry list by a 16-bit index (0x0084da40, 0x0084da70).

// src: GUESS (confidence: low)
class Entry_0084da40 {
public:
    // src: GUESS (confidence: low)
    virtual void VFunc00();
    // src: GUESS (confidence: low)
    virtual void VFunc01();
    // src: GUESS (confidence: low)
    virtual void VFunc02();
    // src: GUESS (confidence: low)
    virtual void VFunc03();
    // src: GUESS (confidence: low)
    virtual void VFunc04();
    // src: GUESS (confidence: low)
    virtual void VFunc05();
    // src: GUESS (confidence: low)
    virtual void VFunc06();
    // src: GUESS (confidence: low)
    virtual void VFunc07();
    // src: GUESS (confidence: low)
    virtual void VFunc08();
    // src: GUESS (confidence: low)
    virtual void VFunc09();
    // src: GUESS (confidence: low)
    virtual void VFunc10();
    // src: GUESS (confidence: low)
    virtual int VFunc11();
};

// src: GUESS (confidence: low)
struct Table_0084da40 {
    // src: GUESS (confidence: low)
    char m_pad00[0x4c];
    // src: GUESS (confidence: medium)
    std::vector<Entry_0084da40*> m_entries;  // 0x4c
};

// src: GUESS (confidence: low)
static inline bool IsValidIndex_0084da40(const std::vector<Entry_0084da40*>& v, int i) {
    return i >= 0 && i <= (int)v.size() - 1;
}

// src: GUESS (confidence: low)
class Ref_0084da40 {
public:
    // src: GUESS (confidence: low)
    int m_i00;
    // src: GUESS (confidence: medium)
    Table_0084da40* m_pTable;       // 0x04
    // src: GUESS (confidence: low)
    char m_pad08[0x0e];
    // src: GUESS (confidence: medium)
    short m_sIndex;                 // 0x16

    // src: GUESS (confidence: medium) [0x0084da40]
    void* GetEntry();
    // src: GUESS (confidence: low) [0x0084da70]
    int CallEntry11();

    // src: GUESS (confidence: low)
    // The entry, or null when the index is out of range.
    Entry_0084da40* Lookup() {
        int iIndex = m_sIndex;
        std::vector<Entry_0084da40*>& entries = m_pTable->m_entries;
        if (!IsValidIndex_0084da40(entries, iIndex))
            return 0;
        return entries[iIndex];
    }
};
