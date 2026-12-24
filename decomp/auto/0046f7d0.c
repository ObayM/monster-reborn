#include "../decomp.h"

/* updates cursor/selection state flags from the current object and coordinates */
GAME_FN(0x46f7d0, THISCALL, void, sub_46f7d0_46f7d0, (uint8_t *self)) {
    uint8_t *frame;
    uint8_t *obj;
    uint8_t *vt;
    uint8_t *edi;
    int32_t x, y;
    uint32_t u1, u2;
    uint8_t bVar1, bVar2, bVar5;
    uint8_t al, cl;

    if (self[0xc0] == 0) {
        return;
    }
    if (self[0xd5] == 0) {
        return;
    }

    frame = (uint8_t *)guest_frame();

    obj = FIELD(uint8_t *, self, 0xd0);
    vt = *(uint8_t **)obj;
    CALL_THIS(*(uint32_t *)(vt + 0x04), obj, frame + 0x10, frame + 0x0c);

    x = ORIG_STACK(int32_t, 0x10);
    y = ORIG_STACK(int32_t, 0x0c);

    if ((x > FIELD(int32_t, self, 0xa0)) &&
        (x < (int32_t)((uint32_t)FIELD(int32_t, self, 0xa0) + (uint32_t)FIELD(int32_t, self, 0x90))) &&
        (y > FIELD(int32_t, self, 0xa4)) &&
        (y < (int32_t)((uint32_t)FIELD(int32_t, self, 0xa4) + (uint32_t)FIELD(int32_t, self, 0x94)))) {

        self[0xcc] = 1;
        CALL_THIS(0x46f970, self, FIELD(uint32_t, self, 0xa8), frame + 0x14);

        edi = (uint8_t *)CALL_THIS(0x417f40, GAME_VAR(uint32_t, 0x5f3380),
                                   FIELD(uint32_t, self, 0x98));
        vt = *(uint8_t **)edi;
        CALL_THIS(*(uint32_t *)(vt + 0x40), edi);

        u2 = (uint32_t)ORIG_STACK(int32_t, 0x18) -
             (uint32_t)FIELD(int32_t, self, 0xa4) + (uint32_t)y;
        u1 = (uint32_t)ORIG_STACK(int32_t, 0x14) -
             (uint32_t)FIELD(int32_t, self, 0xa0) + (uint32_t)x;

        bVar5 = (CALL_THIS(*(uint32_t *)(vt + 0x6c), edi, u1, u2) != 0) ? 1 : 0;
    } else {
        self[0xcc] = 0;
        bVar5 = 0;
    }

    obj = FIELD(uint8_t *, self, 0xd0);
    vt = *(uint8_t **)obj;
    CALL_THIS(*(uint32_t *)(vt + 0x14), obj, frame + 0x08, frame + 0x09);

    obj = FIELD(uint8_t *, self, 0xd0);
    vt = *(uint8_t **)obj;
    CALL_THIS(*(uint32_t *)(vt + 0x30), obj, frame + 0x0a, frame + 0x0b);

    al = self[0xcd];
    cl = frame[0x08];
    self[0xc3] = 0;

    if ((al & cl) != 0) {
        bVar1 = 1;
    } else if ((frame[0x09] & self[0xce]) != 0) {
        bVar1 = 1;
    } else {
        bVar1 = 0;
    }

    if ((frame[0x0a] & al) != 0) {
        bVar2 = 1;
    } else if ((frame[0x0b] & self[0xce]) != 0) {
        bVar2 = 1;
    } else {
        bVar2 = 0;
    }

    self[0xc2] = bVar2;

    if (bVar1) {
        if (!bVar5) {
            goto clear_c1;
        }
        self[0xc1] = 1;
    }

    if (bVar5) {
        if (bVar2 == 0) {
            return;
        }
        if (self[0xc1] == 0) {
            return;
        }
        self[0xc3] = 1;
    }

clear_c1:
    self[0xc1] = 0;
}
