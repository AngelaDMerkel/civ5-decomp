#pragma once

#include <set>
#include <vector>

// src: SDK
class FAutoVariableBase;

// src: EXE 0x100aef060
class FAutoArchive
{
public:
    // src: SDK
    virtual ~FAutoArchive() = 0;
    // src: EXE 0x100aef060
    bool hasDeltas() const;

private:
    // src: SDK
    std::vector<FAutoVariableBase*> m_contents;
    // src: SDK
    mutable std::set<FAutoVariableBase*> m_deltas;
};
