#pragma once
#include <winsock2.h>

// c5d-vtable: 0x00a1744c
// A blocking TCP stream over a socket, with an optional receive timeout.
// Slots without a known method are placeholders: rename them as they are found.

// src: EXE [0x00a1744c]
class FTCPNetStream
{
public:
    // src: GUESS (confidence: low)
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    // Receives up to len bytes; 0 on timeout, closed socket or would-block, -1 on error.
    // src: GUESS (confidence: medium) [0x0042e8d0]
    virtual int Read(char* buffer, int len);
    // Like Read, but leaves the data queued.
    // src: GUESS (confidence: medium) [0x0042e9a0]
    virtual int Peek(char* buffer, int len);

    // src: GUESS (confidence: medium)
    SOCKET m_socket;              // +0x04
    char m_pad08[0x18 - 8];
    // src: GUESS (confidence: medium)
    unsigned int m_uTimeoutMs;    // +0x18, 0 = no wait, -1 = forever
};
