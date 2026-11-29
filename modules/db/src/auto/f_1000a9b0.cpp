// c5d-cflags: -/EHsc +/GS-
// src: GUESS (confidence: low)
struct XmlNode_1000a5f0
{
    // src: GUESS (confidence: high) [0x1000a5f0]
    XmlNode_1000a5f0* FindFirstChild(const unsigned char* name, unsigned int len, bool caseSensitive);
};

// A handle wrapping one node of the XML tree.
// src: GUESS (confidence: low)
struct XmlHandle_1000a9b0
{
    int m_pad00;
    XmlNode_1000a5f0* m_node;  // +4

    // src: GUESS 0x1000a9b0 (confidence: medium)
    bool GetFirstChild(XmlHandle_1000a9b0& out, const unsigned char* name, unsigned int len);
};

bool XmlHandle_1000a9b0::GetFirstChild(XmlHandle_1000a9b0& out, const unsigned char* name, unsigned int len)
{
    if (m_node)
    {
        XmlNode_1000a5f0* found = m_node->FindFirstChild(name, len, true);
        if (found)
        {
            out.m_node = found;
            return true;
        }
    }
    return false;
}
