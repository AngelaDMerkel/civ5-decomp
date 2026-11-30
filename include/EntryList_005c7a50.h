#pragma once

// A counted array of 24-byte entries; the getters total one column each.

// src: GUESS (confidence: low)
struct Entry_005c7a50
{
    int m_pad00[2];
    // src: GUESS (confidence: low)
    int m_iValue08;
    // src: GUESS (confidence: low)
    int m_iValue0c;
    // src: GUESS (confidence: low)
    int m_iValue10;
    // src: GUESS (confidence: low)
    int m_iValue14;
};

// src: GUESS (confidence: low)
class EntryList_005c7a50
{
public:
    // src: GUESS (confidence: low) [0x005c7a50]
    int GetTotal() const;
    // src: GUESS (confidence: low) [0x005c7ab0]
    int GetTotal0c() const;
    // src: GUESS (confidence: low) [0x005c7b10]
    int GetTotal10() const;
    // src: GUESS (confidence: low) [0x005c7b70]
    int GetTotal14() const;

    Entry_005c7a50* m_pEntries;
    int m_pad04[4];
    int m_iCount;
};
