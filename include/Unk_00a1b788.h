#pragma once
// c5d-vtable: 0x00a1b788

// src: GUESS (confidence: low)
class Source_0048b7b0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    // src: GUESS (confidence: low)
    virtual int GetId();
};

// src: GUESS (confidence: low)
class Unk_00a1b788
{
public:
    // src: GUESS (confidence: low) [0x0048b7b0]
    Unk_00a1b788(Source_0048b7b0* source, float value);

    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;

    // src: GUESS (confidence: low)
    Source_0048b7b0* m_source;   // +0x04
    // src: GUESS (confidence: low)
    int m_sourceId;              // +0x08
    // src: GUESS (confidence: low)
    float m_value;               // +0x0c
    // src: GUESS (confidence: low)
    float m_elapsed;             // +0x10
    // src: GUESS (confidence: low)
    short m_14;                  // +0x14
    // src: GUESS (confidence: low)
    short m_16;                  // +0x16
};
