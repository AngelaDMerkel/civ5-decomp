#include <winsock2.h>

// src: GUESS (confidence: low)
class Socket_0042e210 {
public:
    // Turns TCP keep-alive on or off; 0 on success, 5 if the socket refused.
    // src: GUESS 0x0042e210 (confidence: medium)
    int SetKeepAlive(bool bEnable);

private:
    int m_pad00;
    // src: GUESS (confidence: high)
    SOCKET m_hSocket;               // +0x04
    int m_pad08;
    // src: GUESS (confidence: low)
    unsigned char m_bFlag0 : 1;     // +0x0c bit 0
    // src: GUESS (confidence: medium)
    unsigned char m_bKeepAlive : 1; // +0x0c bit 1
};

int Socket_0042e210::SetKeepAlive(bool bEnable)
{
    BOOL bValue = bEnable ? TRUE : FALSE;
    if (setsockopt(m_hSocket, SOL_SOCKET, SO_KEEPALIVE, (const char*)&bValue, sizeof(bValue)) != 0) {
        return 5;
    }
    m_bKeepAlive = bEnable;
    return 0;
}
