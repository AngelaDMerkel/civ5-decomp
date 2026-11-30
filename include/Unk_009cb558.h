#pragma once
// c5d-vtable: 0x009cb558

// src: GUESS (confidence: low)
struct RefCounted_009cb558 {
    virtual void DeleteThis(int flags) = 0;
    int m_refs;
};

// Intrusive reference: releases its object when the count drops to zero.
// src: GUESS (confidence: low)
template <class T>
struct RefPtr_009cb558 {
    T* m_p;

    inline ~RefPtr_009cb558()
    {
        if (m_p != 0)
        {
            T* p = m_p;
            if (--p->m_refs <= 0)
                p->DeleteThis(1);
        }
    }
};

// src: GUESS (confidence: low)
struct ItemList_009cb558 {
    int m_count;
    void** m_items;
};

// src: GUESS (confidence: low)
class Unk_009cb558 {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    // src: GUESS (confidence: low)
    virtual void VisitItem(void* item, unsigned int flags, int context) = 0;

    void VisitItems(const ItemList_009cb558* items, RefPtr_009cb558<RefCounted_009cb558> owner,
                    int context, unsigned int flags);
};
