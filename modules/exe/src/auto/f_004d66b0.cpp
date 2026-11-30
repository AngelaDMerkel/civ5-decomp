// Replaces every backslash and '/' in a buffer of the given length with a chosen character.

// src: GUESS (confidence: medium) [0x004d66b0]
bool ReplacePathSeparators_004d66b0(char* path, unsigned int length, char replacement)
{
    if (path == 0 || length == 0)
        return false;
    for (unsigned int i = 0; i < length; ++i)
    {
        if (path[i] == '\\' || path[i] == '/')
            path[i] = replacement;
    }
    return true;
}
