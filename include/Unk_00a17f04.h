#pragma once
// c5d-vtable: 0x00a17f04

class Target_00429250;

// src: GUESS (confidence: low)
class Unk_00a17f04
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    // src: GUESS (confidence: low) [0x00429250]
    virtual void ApplyTo(Target_00429250* target);

    char m_pad04[0x1c - 0x04];
    // src: GUESS (confidence: low)
    int m_value;   // +0x1c
    char m_pad20[0x30 - 0x20];
    // src: GUESS (confidence: low)
    bool m_flag;   // +0x30
};
