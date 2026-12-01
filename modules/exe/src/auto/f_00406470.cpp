// c5d-cflags: +/GS-
#include <stdexcept>

// Emits std::runtime_error's implicit copy constructor out of line.
// src: GUESS (confidence: low)
std::runtime_error* CopyRuntimeError_00406470(const std::runtime_error& error)
{
    return new std::runtime_error(error);
}
