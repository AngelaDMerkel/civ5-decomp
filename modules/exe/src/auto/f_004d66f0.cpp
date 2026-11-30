// Finds the last '.' in a char buffer of the given length: returns it, and the length from
// there to the end through outLength (null and 0 when there is none).

// src: GUESS (confidence: medium) [0x004d66f0]
const char* FindExtension_004d66f0(const char* text, unsigned int length, unsigned int* outLength)
{
    *outLength = 0;
    const char* found = 0;
    if (text != 0 && length != 0)
    {
        for (unsigned int i = 0; i < length; ++i)
        {
            if (text[i] == '.')
            {
                found = &text[i];
                *outLength = length - i;
            }
        }
    }
    return found;
}
