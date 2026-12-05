#include "FDataStream.h"

// src: GUESS (confidence: low) [0x00489670]
struct NetHostName_00489670
{
    char m_pad[0x1c];
};

// src: GUESS (confidence: low) [0x007d34f0]
struct NetAddress_007d34f0
{
    int m_type;
    unsigned int m_port;
    unsigned __int64 m_id;
    NetHostName_00489670 m_host;
};

// src: GUESS (confidence: low) [0x00489670]
FDataStream& operator<<(FDataStream& kStream, const NetHostName_00489670& kHost);

// src: GUESS (confidence: low) [0x007d34f0]
FDataStream& operator<<(FDataStream& kStream, const NetAddress_007d34f0& kAddr)
{
    char cType = (char)kAddr.m_type;
    kStream << cType;
    kStream << kAddr.m_port;
    if (kAddr.m_type == 2)
    {
        unsigned __int64 id = kAddr.m_id;
        kStream << id;
    }
    else
    {
        kStream << kAddr.m_host;
    }
    return kStream;
}
