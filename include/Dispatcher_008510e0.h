#pragma once

// Something that forwards items to a listener held at 0x28c, after checking that
// the item is worth sending (0x008510e0, 0x00851110).

// src: GUESS (confidence: low)
struct Item_008510e0 {
    // src: GUESS (confidence: low)
    char m_pad00[0x4c];
    // src: GUESS (confidence: medium)
    int m_iCount;                   // 0x4c
};

// src: GUESS (confidence: low)
struct Item_00851110 {
    // src: GUESS (confidence: low)
    char m_pad00[0x18];
    // src: GUESS (confidence: medium)
    int m_i18;                      // 0x18
};

// src: GUESS (confidence: low)
class Listener_008510e0 {
public:
    // src: GUESS (confidence: low)
    virtual void VFunc0();
    // src: GUESS (confidence: low)
    virtual void VFunc1();
    // src: GUESS (confidence: low)
    virtual void VFunc2();
    // src: GUESS (confidence: low)
    virtual void VFunc3();
    // src: GUESS (confidence: low)
    virtual void OnItem_10(Item_008510e0* pItem);
    // src: GUESS (confidence: low)
    virtual void OnItem_14(Item_00851110* pItem);
};

// src: GUESS (confidence: low)
class Dispatcher_008510e0 {
public:
    // src: GUESS (confidence: low)
    char m_pad00[0x28c];
    // src: GUESS (confidence: medium)
    Listener_008510e0* m_pListener; // 0x28c

    // src: GUESS (confidence: medium) [0x008510e0]
    bool Send(Item_008510e0* pItem);
    // src: GUESS (confidence: medium) [0x00851110]
    bool Send2(Item_00851110* pItem);
};
