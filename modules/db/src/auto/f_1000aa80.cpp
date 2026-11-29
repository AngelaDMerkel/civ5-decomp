// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-pch: string
#include <string>

// src: GUESS (confidence: low)
struct XmlNode_1000a5f0
{
    // src: GUESS (confidence: high) [0x1000a5f0]
    XmlNode_1000a5f0* FindFirstChild(const unsigned char* name, unsigned int len, bool caseSensitive);
};

// Follows a '/'-separated path of element names down from node; 0 if a step is missing.
// src: GUESS 0x1000aa80 (confidence: medium)
XmlNode_1000a5f0* FindPath_1000aa80(XmlNode_1000a5f0* node, const std::string& path)
{
    std::string::size_type start = path.find_first_not_of('/', 0);
    std::string::size_type end = path.find_first_of('/', start);
    if (std::string::npos == end && std::string::npos == start)
    {
        return 0;
    }
    std::string name = path.substr(start, end - start);
    XmlNode_1000a5f0* child = node->FindFirstChild((const unsigned char*)name.c_str(), name.length(), true);
    if (child)
    {
        std::string::size_type next = path.find_first_not_of('/', end);
        if (next == std::string::npos)
        {
            return child;
        }
        std::string rest = path.substr(next, path.length() - next);
        return FindPath_1000aa80(child, rest);
    }
    return 0;
}
