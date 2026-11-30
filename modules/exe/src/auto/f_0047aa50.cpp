// src: GUESS (confidence: low)
struct TreeItem_0047aa50 {
    unsigned char m_pad0[0x18];
    // src: GUESS (confidence: low)
    TreeItem_0047aa50* m_pFirstChild;   // +0x18
    unsigned char m_pad1c[0x2c - 0x1c];
    // src: GUESS (confidence: low)
    TreeItem_0047aa50* m_pNextSibling;  // +0x2c
};

// src: GUESS (confidence: low) [0x0047aa50]
int CountDescendants_0047aa50(TreeItem_0047aa50* pItem, int iDepth)
{
    int iCount = 0;
    if (iDepth == -1 || iDepth > 0)
    {
        for (TreeItem_0047aa50* pChild = pItem->m_pFirstChild; pChild != 0; pChild = pChild->m_pNextSibling)
            iCount += CountDescendants_0047aa50(pChild, iDepth - 1) + 1;
    }
    return iCount;
}
