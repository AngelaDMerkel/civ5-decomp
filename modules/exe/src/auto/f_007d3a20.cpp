// c5d-cflags: -/GL
// c5d-pch: string
#include <string>
#include "Localization/String.h"

// src: EXE [0x007d3a20]
Localization::String* PushLocalizationStringArg(Localization::String* text, const std::string& value)
{
    text->PushArgument(value.c_str());
    return text;
}
