#include "../decomp.h"

/* constructor: initialises a path/filter object whose embedded string (at +4) is set to "*.*" */
GAME_FN(0x4a5010, THISCALL, uint32_t, FileFinder_Construct, (uint32_t self)) {
    uint32_t ebx = self + 4;
    const char *src = (const char *)ADDR(FileFinder_AllFilesPattern);
    uint32_t len, i;
    uint8_t junk = 0;

    FIELD(uint8_t, self, 4) = junk;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x14) = junk;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x44) = 0;
    FIELD(uint8_t, self, 0x40) = junk;
    FIELD(uint32_t, self, 0x48) = 0;
    FIELD(uint32_t, self, 0x4c) = 0;
    FIELD(uint32_t, self, 0) = ADDR(FileFinder_Vtable);
    FIELD(uint32_t, self, 0x24) = 0xffffffff;
    FIELD(uint32_t, self, 0x34) = 0xffffffff;
    FIELD(uint32_t, self, 0x2c) = 0;

    len = 0;
    while (src[len] != 0) len++;

    if (CALL_THIS(AT_String_MaxSize, ebx) < len) {
        CALL(String_ThrowLengthError);
    }

    {
        uint32_t ptr = FIELD(uint32_t, ebx, 4);
        int docopy = 1;
        int needAlloc = 0;
        if (ptr == 0 || FIELD(uint8_t, ptr, -1) == 0 || FIELD(uint8_t, ptr, -1) == 0xff) {
            if (len == 0) {
                CALL(String_Tidy, ebx, 1);
                docopy = 0;
            } else {
                uint32_t cap = FIELD(uint32_t, ebx, 0xc);
                if (cap > 0x1f || cap < len) {
                    CALL(String_Tidy, ebx, 1);
                    needAlloc = 1;
                }
            }
        } else {
            uint8_t rc = FIELD(uint8_t, ptr, -1);
            if (len == 0) {
                FIELD(uint8_t, ptr, -1) = (uint8_t)(rc - 1);
                CALL(String_Tidy, ebx, 0);
                docopy = 0;
            } else {
                needAlloc = 1;
            }
        }
        if (docopy) {
            uint32_t dst;
            if (needAlloc) {
                CALL(String_Grow, ebx, len);
            }
            dst = FIELD(uint32_t, ebx, 4);
            for (i = 0; i < len; i++) {
                FIELD(uint8_t, dst, i) = (uint8_t)src[i];
            }
            CALL(String_SetLength, ebx, len);
        }
    }

    FIELD(uint8_t, self, 0x28) = 1;
    FIELD(uint8_t, self, 0x29) = 1;
    FIELD(uint8_t, self, 0x30) = 0;
    return self;
}
