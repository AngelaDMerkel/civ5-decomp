#pragma once
#include <new>
#include "XmlCharRefs_10009f00.h"

// The XML document the serializer parses into: a rapidxml-style node tree followed by
// its 64 KB arena (the same object XmlDoc_1000afe0 calls ArenaData_1000afe0). Parse
// errors return false/0 instead of throwing.

extern "C" void* malloc(unsigned int size);

// Whitespace, element-name and attribute-name characters.
// src: GUESS (confidence: medium)
extern const unsigned char g_xmlWhitespace_10078c60[256];
// src: GUESS (confidence: medium)
extern const unsigned char g_xmlNodeName_10078d60[256];
// src: GUESS (confidence: medium)
extern const unsigned char g_xmlAttrName_10078e60[256];
// Text and the stop set for element contents.
// src: GUESS (confidence: low)
extern const unsigned char g_xmlCharClass_10079360[256];
// src: GUESS (confidence: low)
extern const unsigned char g_xmlCharClass_10079560[256];
// The empty string a node without a value reports.
// src: GUESS (confidence: low)
extern const unsigned char g_empty_1061b6e4[];

// Attribute value decoders for '...' and "..." values.
// src: GUESS 0x10009aa0 (confidence: medium)
char* ExpandSingleQuoted_10009aa0(char*& text);
// src: GUESS 0x10009cd0 (confidence: medium)
char* ExpandDoubleQuoted_10009cd0(char*& text);

// src: GUESS (confidence: medium)
template<const unsigned char* kTable>
inline void SkipChars_1000b080(char*& text)
{
    char* tmp = text;
    while (kTable[(unsigned char)*tmp]) {
        ++tmp;
    }
    text = tmp;
}

// src: GUESS (confidence: low)
struct XmlNode_1000b080;

// src: GUESS (confidence: medium)
struct XmlAttribute_1000b080 {
    XmlAttribute_1000b080() : m_name(0), m_value(0), m_parent(0) {}

    void SetName(char* name, unsigned int size)
    {
        m_name = name;
        m_nameSize = size;
    }

    void SetValue(char* value, unsigned int size)
    {
        m_value = value;
        m_valueSize = size;
    }

    char* m_name;                       // +0x00
    char* m_value;                      // +0x04
    unsigned int m_nameSize;            // +0x08
    unsigned int m_valueSize;           // +0x0c
    XmlNode_1000b080* m_parent;         // +0x10
    XmlAttribute_1000b080* m_prev;      // +0x14
    XmlAttribute_1000b080* m_next;      // +0x18
};

// src: GUESS (confidence: medium)
struct XmlNode_1000b080 {
    XmlNode_1000b080(int type)
        : m_name(0), m_value(0), m_parent(0), m_type(type), m_firstNode(0), m_firstAttribute(0) {}

    const char* Value() const { return m_value ? m_value : (const char*)g_empty_1061b6e4; }

    void SetName(char* name, unsigned int size)
    {
        m_name = name;
        m_nameSize = size;
    }

    void SetValue(char* value, unsigned int size)
    {
        m_value = value;
        m_valueSize = size;
    }

    void AppendNode(XmlNode_1000b080* child)
    {
        if (m_firstNode) {
            child->m_prevSibling = m_lastNode;
            m_lastNode->m_nextSibling = child;
        } else {
            child->m_prevSibling = 0;
            m_firstNode = child;
        }
        m_lastNode = child;
        child->m_parent = this;
        child->m_nextSibling = 0;
    }

    void AppendAttribute(XmlAttribute_1000b080* attribute)
    {
        if (m_firstAttribute) {
            attribute->m_prev = m_lastAttribute;
            m_lastAttribute->m_next = attribute;
        } else {
            attribute->m_prev = 0;
            m_firstAttribute = attribute;
        }
        m_lastAttribute = attribute;
        attribute->m_parent = this;
        attribute->m_next = 0;
    }

    char* m_name;                       // +0x00
    char* m_value;                      // +0x04
    unsigned int m_nameSize;            // +0x08
    unsigned int m_valueSize;           // +0x0c
    XmlNode_1000b080* m_parent;         // +0x10
    int m_type;                         // +0x14
    XmlNode_1000b080* m_firstNode;      // +0x18
    XmlNode_1000b080* m_lastNode;       // +0x1c
    XmlAttribute_1000b080* m_firstAttribute; // +0x20
    XmlAttribute_1000b080* m_lastAttribute;  // +0x24
    XmlNode_1000b080* m_prevSibling;    // +0x28
    XmlNode_1000b080* m_nextSibling;    // +0x2c
};

// The arena at +0x30 (same layout as ArenaPool_10008b20; its out-of-line Alloc is 0x10008b20).
// src: GUESS (confidence: low)
struct XmlPool_1000b080 {
    struct Chunk {
        Chunk(Chunk* n) : next(n), cursor((char*)this + 8) {}
        Chunk* next;
        char* cursor;
    };

    // src: GUESS 0x10008b20 (confidence: medium)
    void* Alloc(unsigned int size)
    {
        if ((unsigned int)(m_head->cursor - (char*)m_head - 8) + size > m_remaining) {
            unsigned int blockSize = (size <= 0x10000) ? 0x10000 : size;
            void* mem;
            if (m_pAlloc != 0) {
                m_remaining = blockSize;
                mem = m_pAlloc(blockSize + 8);
            } else {
                m_remaining = blockSize;
                mem = malloc(blockSize + 8);
                if (mem == 0) {
                    return 0;
                }
            }
            m_head = new (mem) Chunk(m_head);
        }
        void* result = m_head->cursor;
        m_head->cursor += size;
        return result;
    }

    Chunk* m_head;
    unsigned int m_remaining;
    Chunk m_base;
    char m_buf[0x10000];
    void* (*m_pAlloc)(unsigned int);
};

// src: GUESS (confidence: medium)
struct XmlDocument_1000b080 : public XmlNode_1000b080 {
    // src: GUESS 0x1000b080 (confidence: medium)
    bool Parse(char* text);
    // src: GUESS 0x1000ad60 (confidence: medium)
    XmlNode_1000b080* ParseNode(char*& text);
    // src: GUESS 0x1000abb0 (confidence: medium)
    XmlNode_1000b080* ParseElement(char*& text);
    // src: GUESS 0x1000a750 (confidence: medium)
    bool ParseAttributes(char*& text, XmlNode_1000b080* node);
    // src: GUESS 0x1000aeb0 (confidence: medium)
    bool ParseContents(char*& text, XmlNode_1000b080* node);

    // The constructs the parser skips (they don't use the object; also matched as free
    // functions under SkipProcessingInstruction_1000ac80 and friends).
    // src: GUESS 0x1000ac80 (confidence: medium)
    XmlNode_1000b080* SkipXmlDeclaration(char*& text);
    // src: GUESS 0x10009970 (confidence: medium)
    XmlNode_1000b080* SkipProcessingInstruction(char*& text);
    // src: GUESS 0x100099a0 (confidence: medium)
    XmlNode_1000b080* SkipComment(char*& text);
    // src: GUESS 0x100099d0 (confidence: medium)
    XmlNode_1000b080* SkipCData(char*& text);
    // src: GUESS 0x10009a00 (confidence: medium)
    XmlNode_1000b080* SkipDoctype(char*& text);

    XmlPool_1000b080 m_pool;            // +0x30
};
