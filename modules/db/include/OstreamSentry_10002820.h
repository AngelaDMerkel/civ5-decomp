#pragma once
#include <ostream>

// An ostream insertion guard: locks the stream buffer and flushes the tied
// stream on entry; finishes the insert and unlocks on exit.
// src: GUESS (confidence: medium)
class OstreamSentry_10002820 {
public:
    // src: GUESS 0x100027a0 (confidence: medium)
    explicit OstreamSentry_10002820(std::ostream& os);
    // src: GUESS 0x10002820 (confidence: medium)
    ~OstreamSentry_10002820();

private:
    std::ostream& m_os;    // +0x00
    // src: GUESS (confidence: medium)
    bool m_bOk;            // +0x04
};
