#include "../decomp.h"

/* Copies the object's data (vtable[0x2c]) into a byte vector (size from vtable[0x30]), resizing the vector first; returns 0 on success, else the nonzero result of vtable[0x1c] */
GAME_FN(0x543be0, THISCALL, uint32_t, GameFile_LoadIntoVector, (void *self, uint32_t a, uint8_t *vec)) {
    uint32_t *vt = *(uint32_t **)self;
    uint32_t r = CALL_THIS(vt[0x1c / 4], self, a);
    if (r != 0) {
        return r;
    }
    uint32_t n = CALL_THIS((*(uint32_t **)self)[0x30 / 4], self);
    uint8_t fill = 0;
    uint32_t begin = FIELD(uint32_t, vec, 4);
    uint32_t size;
    if (begin == 0) {
        size = 0;
    } else {
        size = FIELD(uint32_t, vec, 8) - begin;
    }
    if (size < n) {
        uint32_t cur = (begin == 0) ? 0 : (FIELD(uint32_t, vec, 8) - begin);
        CALL(Vector_InsertBytes, vec, FIELD(uint32_t, vec, 8), n - cur, &fill);
    } else if (begin != 0) {
        uint32_t end = FIELD(uint32_t, vec, 8);
        if (n < end - begin) {
            FIELD(uint32_t, vec, 8) = begin + n;
        }
    }
    uint8_t *dst = (uint8_t *)FIELD(uint32_t, vec, 4);
    uint8_t *src = (uint8_t *)CALL_THIS((*(uint32_t **)self)[0x2c / 4], self);
    uint32_t i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
    return 0;
}
