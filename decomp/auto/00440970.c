#include "../decomp.h"

/* initializes two 0xb8-byte entries in an array when the object's flag at 0x14 is clear */
GAME_FN(0x440970, THISCALL, void, PositionDialog_Draw, (void *self, uint32_t arg)) {
    CALL(Dialog_Draw, self, arg);
    if (FIELD(uint32_t, self, 0x14) == 0) {
        int32_t half = (int32_t)FIELD(int32_t, self, 0x30) / 2;
        int32_t A = (int32_t)((uint32_t)half + FIELD(uint32_t, self, 0x20) - 0x32u);
        int32_t base = FIELD(int32_t, self, 0x1c);
        uint32_t ecxOff = 0x1d8;
        int32_t edi = 0;
        do {
            int32_t B = (int32_t)((uint32_t)base + (uint32_t)edi - 0x32u);
            FIELD(int32_t, self, ecxOff - 0xb4) = A;
            FIELD(uint8_t, self, ecxOff - 0xce) = 1;
            FIELD(int32_t, self, ecxOff - 0xb8) = B;
            FIELD(int32_t, self, ecxOff - 0xc8) = B;
            FIELD(int32_t, self, ecxOff - 0xc0) = B;
            FIELD(int32_t, self, ecxOff - 0xc4) = A;
            FIELD(int32_t, self, ecxOff - 0xbc) = A;
            edi += 0x64;
            ecxOff += 0xb8;
        } while (edi < 0xc8);
    }
}
