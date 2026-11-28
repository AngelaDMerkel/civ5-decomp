// Nexus::CommunicatorTCPIP, primary vtable slot 0: forwards to the fifth
// virtual of the connection object at +0x20.

namespace Nexus
{

// src: GUESS (confidence: low)
class Connection_00421ba0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    // src: GUESS (confidence: low)
    virtual void Poll(int a);
};

// Same object as Nexus::CommunicatorTCPIP (RTTI); suffixed so this file's
// partial layout stays separate from the other files that declare it.
// src: EXE [0x00a1746c]
class CommunicatorTCPIP_00421ba0
{
public:
    // src: GUESS (confidence: low) [0x00421ba0]
    virtual void Update(int a);

    char m_pad4[0x20 - 4];
    // src: GUESS (confidence: low)
    Connection_00421ba0 m_connection;
};

void CommunicatorTCPIP_00421ba0::Update(int a)
{
    m_connection.Poll(a);
}

} // namespace Nexus
