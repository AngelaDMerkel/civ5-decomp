#include "FAutoArchive.h"

// src: EXE 0x100aef060
bool FAutoArchive::hasDeltas() const
{
    return !m_deltas.empty();
}
