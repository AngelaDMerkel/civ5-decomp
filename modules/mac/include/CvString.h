#pragma once

#include <string>

// src: SDK
// src: EXE 0x100581d90
class CvString : public std::string
{
public:
    CvString() {}
};

static_assert(sizeof(CvString) == 24, "Expected the x86-64 Darwin libc++ string layout");
