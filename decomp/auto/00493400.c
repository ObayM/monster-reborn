#include "../decomp.h"

/* allocates a 0x40-byte object, installs its vtables and returns a pointer to its embedded subobject */
GAME_FN(0x493400, CDECLCALL, uint32_t, AllocObject_493400, (void)) {
    uint32_t obj = CALL(new_54a1d0, 0x40);
    if (obj == 0) {
        return 0;
    }
    *(uint32_t *)(obj + 0x00) = 0x5dc084;
    *(uint32_t *)(obj + 0x3c) = STR(0x5dc034, "$<\\");
    uint32_t vt = *(uint32_t *)(obj + 0x00);
    uint32_t off = *(uint32_t *)(vt + 0x04);
    *(uint32_t *)(obj + off) = 0x5dc060;
    vt = *(uint32_t *)(obj + 0x00);
    off = *(uint32_t *)(vt + 0x04);
    *(uint32_t *)(obj + off - 0x04) = off - 0x3c;
    *(uint32_t *)(obj + 0x08) = 0;
    *(uint8_t *)(obj + 0x05) = 0;
    *(uint8_t *)(obj + 0x04) = 0;
    vt = *(uint32_t *)(obj + 0x00);
    off = *(uint32_t *)(vt + 0x04);
    return obj + off;
}
