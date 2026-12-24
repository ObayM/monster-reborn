#include "../decomp.h"

/* Builds the source and rotated destination quads for an object of size w x h (rotation 0x5a/0xb4/0x10e/other, optional 16.16 scale) and passes them to 0x5203c0 */
GAME_FN(0x4226c0, CDECLCALL, uint32_t, Sprite_DrawRotated_4226c0, (uint32_t self, uint32_t obj, int32_t x, int32_t y, int32_t rot, int32_t scale)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t objCopy = obj;
    int32_t dimA = 0;
    int32_t *dimBslot = (int32_t *)(frame + 0x58);

    uint32_t vt = *(uint32_t *)objCopy;
    CALL_THIS(((uint32_t *)vt)[0x38 / 4], objCopy, &dimA, dimBslot);

    int32_t w0 = dimA;
    int32_t h0 = *dimBslot;

    int32_t Q[8];
    int32_t P[8];

    Q[0] = 0;
    Q[1] = 0;
    Q[2] = w0 - 1;
    Q[3] = 0;
    Q[4] = w0 - 1;
    Q[5] = h0 - 1;
    Q[6] = 0;
    Q[7] = h0 - 1;

    int32_t w = w0;
    int32_t h = h0;
    if (scale != 0) {
        w = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), w0, scale, 0x10000);
        h = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), h0, scale, 0x10000);
        *dimBslot = h;
    }

    if (rot == 0x5a) {
        int32_t a = h + x - 1;
        int32_t b = w + y - 1;
        P[1] = y;
        P[4] = x;
        P[6] = x;
        P[0] = a;
        P[2] = a;
        P[7] = y;
        P[3] = b;
        P[5] = b;
    } else if (rot == 0xb4) {
        int32_t c = w + x - 1;
        int32_t d = h + y - 1;
        P[2] = x;
        P[4] = x;
        P[0] = c;
        P[1] = d;
        P[3] = d;
        P[5] = y;
        P[6] = c;
        P[7] = y;
    } else if (rot == 0x10e) {
        int32_t c = w + y - 1;
        int32_t d = h + x - 1;
        P[0] = x;
        P[1] = c;
        P[2] = x;
        P[3] = y;
        P[4] = d;
        P[5] = y;
        P[6] = d;
        P[7] = c;
    } else {
        int32_t c = w + x - 1;
        int32_t d = h + y - 1;
        P[0] = x;
        P[1] = y;
        P[2] = c;
        P[3] = y;
        P[4] = c;
        P[5] = d;
        P[6] = x;
        P[7] = d;
    }

    return CALL_THIS(0x5203c0, self, objCopy, Q, P, 0, 0, 4);
}
