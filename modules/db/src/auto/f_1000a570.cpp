// c5d-cflags: -/EHsc +/GS-
// src: GUESS (confidence: low)
struct XmlNode_100097c0
{
    // src: GUESS (confidence: high) [0x100097c0]
    XmlNode_100097c0* FindChild(const unsigned char* name, unsigned int len, bool caseSensitive);
};

// A handle wrapping one node of the XML tree.
// src: GUESS (confidence: low)
struct XmlHandle_1000a570
{
    int m_pad00;
    XmlNode_100097c0* m_node;  // +4

    // src: GUESS 0x1000a570 (confidence: medium)
    bool GetChild(XmlHandle_1000a570& out, const unsigned char* name, unsigned int len);
};

bool XmlHandle_1000a570::GetChild(XmlHandle_1000a570& out, const unsigned char* name, unsigned int len)
{
    if (m_node)
    {
        XmlNode_100097c0* found = m_node->FindChild(name, len, true);
        if (found)
        {
            out.m_node = found;
            return true;
        }
    }
    return false;
}
