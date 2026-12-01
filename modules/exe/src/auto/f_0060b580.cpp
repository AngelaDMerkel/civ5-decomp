// src: GUESS (confidence: low) [0x0060b580]

unsigned int __stdcall CountFlags_0060b580(int unused, unsigned char mask, unsigned char mode) {
    unsigned int count = 0;
    if (mode == 1) {
        count = 1;
        if (mask & 1) {
            count = 2;
        }
    } else if (mode == 2) {
        count = 0;
        if (mask & 1) {
            count = 1;
        }
    }
    if (mode == 1 || mode == 2) {
        if ((mask & 2) && count < 5) {
            count++;
        }
        if ((mask & 4) && count < 5) {
            count++;
        }
        if ((mask & 8) && count < 5) {
            count++;
        }
        if ((mask & 0x10) && count < 5) {
            count++;
        }
        if ((mask & 0x20) && count < 5) {
            count++;
        }
    }
    return count;
}
