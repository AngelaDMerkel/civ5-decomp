// c5d-cflags: +/GS-
#include <stdexcept>

// Emits std::logic_error's implicit copy constructor out of line.
// src: GUESS (confidence: low)
std::logic_error* CopyLogicError_00402300(const std::logic_error& error)
{
    return new std::logic_error(error);
}
