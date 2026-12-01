// src: GUESS (confidence: medium) [0x0082ee30]
int GetFlag82ee30(unsigned int code) {
    int ret = 0;
    switch (code) {
    case 71:
        ret = 4;
        break;
    case 10:
    case 11:
    case 16:
    case 17:
        ret = 0x40;
        break;
    case 2:
    case 3:
        ret = 0x80;
        break;
    case 61:
    case 62:
    case 65:
    case 74:
    case 77:
    case 271:
        ret = 8;
        break;
    case 54:
    case 55:
    case 56:
    case 265:
    case 266:
    case 267:
    case 269:
    case 272:
    case 273:
        ret = 0x10;
        break;
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 34:
    case 40:
    case 41:
    case 42:
    case 87:
    case 257:
    case 258:
    case 270:
    case 278:
    case 279:
    case 280:
        ret = 0x20;
        break;
    }
    return ret;
}
