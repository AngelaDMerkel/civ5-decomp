// src: GUESS (confidence: medium) [0x00786030]
struct TreeNode_00786030
{
    TreeNode_00786030* m_left;    // 0x00
    TreeNode_00786030* m_parent;  // 0x04
    TreeNode_00786030* m_right;   // 0x08
    unsigned char m_pad0c[0x109]; // 0x0C..0x114
    unsigned char m_isnil;        // 0x115
};

struct TreeIter_00786030
{
    TreeNode_00786030* m_ptr;

    void Dec();
};

// src: GUESS (confidence: medium) [0x00786030]
void TreeIter_00786030::Dec()
{
    if (m_ptr->m_isnil)
    {
        m_ptr = m_ptr->m_right;
    }
    else if (!m_ptr->m_left->m_isnil)
    {
        TreeNode_00786030* p = m_ptr->m_left;
        while (!p->m_right->m_isnil)
            p = p->m_right;
        m_ptr = p;
    }
    else
    {
        TreeNode_00786030* p;
        while (!(p = m_ptr->m_parent)->m_isnil && m_ptr == p->m_left)
            m_ptr = p;
        if (!m_ptr->m_isnil)
            m_ptr = p;
    }
}
