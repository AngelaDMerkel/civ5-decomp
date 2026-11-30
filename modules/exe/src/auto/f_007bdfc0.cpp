// c5d-cflags: -/GL
// c5d-pch: stdio.h string
// Formats a NetCivChosen message for logging.
#include <stdio.h>
#include <string>

// src: EXE [0x009bd690]
struct NetCivChosen {
    char pad[0x30];
    // src: EXE [0x009bd690]
    int m_eID;
    // src: EXE [0x009bd690]
    std::string m_szName;
    // src: EXE [0x009bd690]
    std::string m_szPassword;

    // src: GUESS (confidence: medium) [0x007bdfc0]
    void format(char* buf, size_t size);
};

void NetCivChosen::format(char* buf, size_t size) {
    int eID = m_eID;
    sprintf_s(buf, size, "NetCivChosen : m_eID=%d, m_szName=\"%s\", m_szPassword=\"%s\"",
              eID, m_szName.c_str(), m_szPassword.c_str());
}
