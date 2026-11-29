// c5d-vtable: 0x10078b54
#pragma once

// src: GUESS (confidence: low)
class Unk_10078b54 {
public:
    virtual void Slot0();
    virtual void Slot1();
    // src: GUESS 0x100085f0 (confidence: medium)
    virtual ~Unk_10078b54();  // slot 2: its scalar deleting destructor

    // src: GUESS 0x100085c0 (confidence: medium)
    Unk_10078b54();

private:
    // src: GUESS (confidence: low)
    int m_field04;  // +4
};
