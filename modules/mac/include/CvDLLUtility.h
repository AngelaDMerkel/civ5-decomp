#pragma once

// src: SDK
struct GUID;
// src: SDK
class CvDLLInterfaceIFaceBase;
// src: SDK
class CvString;

namespace Database {
// src: SDK
class Connection;
}

// Partial declaration for compiling individual methods. The original vtable also
// contains methods omitted here.
// src: EXE 0x100581680
class CvDLLUtility
{
public:
    // src: SDK
    virtual void* QueryInterface(GUID interfaceId);
    // src: SDK
    virtual void Destroy();

    // src: SDK
    virtual CvDLLInterfaceIFaceBase* getInterfaceIFace();
    // src: SDK
    virtual void DoTurn();
    // src: SDK
    virtual Database::Connection* GetModsDatabase();
    // src: SDK
    virtual bool IsPitbossHost() const;
    // src: SDK
    virtual CvString GetPitbossSmtpHost() const;
    // src: SDK
    virtual CvString GetPitbossSmtpLogin() const;
    // src: SDK
    virtual CvString GetPitbossSmtpPassword() const;
    // src: SDK
    virtual CvString GetPitbossEmail() const;

private:
    // src: GUESS (confidence: high)
    unsigned int m_referenceCount;
};
