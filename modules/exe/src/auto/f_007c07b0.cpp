// c5d-cflags: -/GL
// c5d-pch: string
#include <stdio.h>
#include <string>

// src: GUESS (confidence: low)
class Vtbl_009c0154
{
public:
    virtual void v00();
    // src: EXE [0x007c07b0]
    virtual void ToString(char* buffer, unsigned int size);

    char m_pad04[0x30 - 0x04];
    // src: EXE
    std::string m_szExeCheck;
    // src: EXE
    std::string m_szDllCheck;
    // src: EXE
    std::string m_szShadersCheck;
    // src: EXE
    std::string m_szAssetsPythonCheck;
    // src: EXE
    std::string m_szAssetsXmlCheck;
};

void Vtbl_009c0154::ToString(char* buffer, unsigned int size)
{
    const char* szAssetsXmlCheck = m_szAssetsXmlCheck.c_str();
    const char* szAssetsPythonCheck = m_szAssetsPythonCheck.c_str();
    const char* szShadersCheck = m_szShadersCheck.c_str();
    const char* szDllCheck = m_szDllCheck.c_str();
    sprintf_s(buffer, size,
        "NetVerifyVersion : m_szExeCheck=\"%s\", m_szDllCheck=\"%s\", m_szShadersCheck=\"%s\", m_szAssetsPythonCheck=\"%s\", m_szAssetsXmlCheck=\"%s\"",
        m_szExeCheck.c_str(), szDllCheck, szShadersCheck, szAssetsPythonCheck, szAssetsXmlCheck);
}
