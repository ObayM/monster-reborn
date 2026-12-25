#include "../decomp.h"

/* Vector deleting destructor of strings. */
GAME_FN(0x549eb0, THISCALL, uint32_t, String_DeleteArray, (uint32_t self, uint32_t flags)) {
    uint32_t mode = flags & 0xff;
    if (mode & 2) {
        /* an array: the element count sits in the four bytes before the first one */
        uint32_t base = self - 4;
        CALL(Array_DestructEach, self, 0x10, FIELD(uint32_t, self, -4), AT_RefString_Tidy);
        if (mode & 1) {
            CALL(Mem_Free, base);
        }
        return base;
    }
    {
        uint32_t text = FIELD(uint32_t, self, 4);
        if (text != 0) {
            uint32_t ref = text - 1;
            uint8_t count = FIELD(uint8_t, text, -1);
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, ref);
            } else {
                FIELD(uint8_t, ref, 0) = (uint8_t)(count - 1);
            }
        }
    }
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    if (mode & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
