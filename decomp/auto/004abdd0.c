#include "../decomp.h"

/* calls vtbl[0xd8], then vtbl[0xe0](a, b, flag, 0); on failure calls Surface_ApplyKeyColor and Surface_SetFillColor(0) */
GAME_FN(0x4abdd0, THISCALL, uint32_t, Surface_CreateCleared, (void *self, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t *vtbl;
    uint32_t flag;
    uint32_t r;

    vtbl = FIELD(uint32_t *, self, 0);
    CALL_THIS(vtbl[0xd8 / 4], self);
    if ((c & 0xff) == 0 && FIELD(uint8_t, self, 0x79) == 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    vtbl = FIELD(uint32_t *, self, 0);
    r = CALL_THIS(vtbl[0xe0 / 4], self, a, b, flag, 0);
    ORIG_STACK(uint32_t, -20) = 0x4abe0a;
    if (r == 0) {
        CALL(Surface_ApplyKeyColor, self);
        CALL(Surface_SetFillColor, self, 0);
        ORIG_STACK(uint32_t, -8) = 0x4abe1e;
        return 0;
    }
    return r;
}
