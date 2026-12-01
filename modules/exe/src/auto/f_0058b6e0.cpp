// src: GUESS (confidence: medium) [0x0058b6e0]
struct TreeNode_0058b6e0
{
    TreeNode_0058b6e0* m_left;   // 0x00
    TreeNode_0058b6e0* m_parent; // 0x04
    TreeNode_0058b6e0* m_right;  // 0x08
    unsigned char m_pad0c[0xc5]; // 0x0C..0xD0
    unsigned char m_isnil;       // 0xD1
};

struct TreeIter_0058b6e0
{
    TreeNode_0058b6e0* m_ptr;

    void Dec();
};

// src: GUESS (confidence: medium) [0x0058b6e0]
void TreeIter_0058b6e0::Dec()
{
    if (m_ptr->m_isnil)
    {
        m_ptr = m_ptr->m_right;
    }
    else if (!m_ptr->m_left->m_isnil)
    {
        TreeNode_0058b6e0* p = m_ptr->m_left;
        while (!p->m_right->m_isnil)
            p = p->m_right;
        m_ptr = p;
    }
    else
    {
        TreeNode_0058b6e0* p;
        while (!(p = m_ptr->m_parent)->m_isnil && m_ptr == p->m_left)
            m_ptr = p;
        if (!m_ptr->m_isnil)
            m_ptr = p;
    }
}
