// src: GUESS (confidence: low)
class Node_0069a1a0;

// src: GUESS (confidence: low)
struct NodeList_0069a1a0
{
    int m_pad00;
    Node_0069a1a0** m_items; // +0x04
    unsigned int m_count;    // +0x08

    Node_0069a1a0** begin() const { return m_items; }
    Node_0069a1a0** end() const { return m_items + m_count; }
};

// src: GUESS (confidence: low)
class Node_0069a1a0
{
public:
    virtual void Unk00();
    virtual void Unk04();
    virtual void Unk08();
    virtual void Unk0c();
    virtual void Unk10();
    virtual void Unk14();
    virtual void Unk18();
    virtual void Unk1c();
    virtual void Unk20();
    virtual void Unk24();
    virtual void Unk28();
    virtual void Unk2c();
    virtual void Unk30();
    virtual void Unk34();
    virtual void Unk38();
    virtual void Unk3c();
    virtual void Unk40();
    virtual void Unk44();
    virtual void Unk48();
    virtual void Unk4c();
    virtual void Unk50();
    virtual void Unk54();
    virtual void Unk58();
    virtual void Unk5c();
    virtual void Unk60();
    virtual void Unk64();
    virtual void Unk68();
    virtual void Unk6c();
    virtual void Unk70();
    virtual void Unk74();
    // src: GUESS (confidence: low)
    virtual int GetOrder();

    bool IsHidden() const { return m_hidden; }
    bool IsDisabled() const { return m_disabled; }

    void FindNearest(Node_0069a1a0** best, int order, bool below);

    char m_pad04[0x3c];
    unsigned m_flag0 : 1;     // +0x40
    unsigned m_hidden : 1;
    unsigned m_flags2 : 15;
    unsigned m_disabled : 1;
    unsigned m_flags18 : 14;
    char m_pad44[0x78 - 0x44];
    NodeList_0069a1a0* m_children; // +0x78
};

// src: GUESS 0x0069a1a0 (confidence: low)
void Node_0069a1a0::FindNearest(Node_0069a1a0** best, int order, bool below)
{
    if (!m_children)
        return;
    Node_0069a1a0** end = m_children->end();
    for (Node_0069a1a0** it = m_children->begin(); it != end; ++it)
    {
        Node_0069a1a0* child = *it;
        if (child->IsDisabled() || child->IsHidden())
            continue;
        int childOrder = child->GetOrder();
        if (childOrder < 0)
            continue;
        if (below)
        {
            if (childOrder < order && (!*best || childOrder > (*best)->GetOrder()))
                *best = *it;
        }
        else
        {
            if (childOrder > order && (!*best || childOrder < (*best)->GetOrder()))
                *best = *it;
        }
    }
    for (Node_0069a1a0** it = m_children->begin(); it != end; ++it)
        (*it)->FindNearest(best, order, below);
}
