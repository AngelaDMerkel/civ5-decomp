#pragma once
// A fixed-capacity buffer that strings are appended to, each with its terminator.

#include <string.h>

// src: GUESS (confidence: low)
template <unsigned int Capacity>
class FixedStringBuffer
{
public:
    // Appends the string and its terminator; does nothing if it wouldn't fit.
    // src: GUESS (confidence: medium) [0x0077cc90] [0x0077ccd0]
    void Append(const char* text);

    // src: GUESS (confidence: low)
    unsigned int m_used;       // +0x00
    // src: GUESS (confidence: low)
    unsigned int m_unk04;      // +0x04
    // src: GUESS (confidence: low)
    char m_data[Capacity];     // +0x08
};

template <unsigned int Capacity>
void FixedStringBuffer<Capacity>::Append(const char* text)
{
    unsigned int size = strlen(text) + 1;
    unsigned int used = m_used + size;
    if (used <= Capacity)
    {
        memcpy(m_data + m_used, text, size);
        m_used = used;
    }
}
