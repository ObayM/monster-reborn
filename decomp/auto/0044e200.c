#include "../decomp.h"

/* constructor: clears fields, builds the subobjects at +0x40 and +0x11c, sets 800x600 and appends one zero dword to the vector at +0x34 */
GAME_FN(0x44e200, THISCALL, uint8_t *, TextInput_Construct, (uint8_t *self)) {
    uint8_t unk;
    uint8_t *esi;
    uint32_t fill;
    uint32_t *vfirst;
    uint32_t *vlast;
    uint32_t *vcap;
    uint32_t *insert;
    int32_t spare;

    unk = ORIG_STACK(uint8_t, 0x13);
    esi = self + 0x30;

    FIELD(uint8_t, self, 0x14) = 0;
    FIELD(uint8_t, self, 0x18) = unk;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x24) = 0;
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint8_t, esi, 0x00) = unk;
    FIELD(uint32_t, esi, 0x04) = 0;
    FIELD(uint32_t, esi, 0x08) = 0;
    FIELD(uint32_t, esi, 0x0c) = 0;

    CALL(TextSprite_Init, self + 0x40);
    CALL(TextKeys_Construct, self + 0x11c);

    FIELD(uint32_t, self, 0x00) = 0;
    FIELD(uint32_t, self, 0x10) = 0xffffff;
    fill = 0;
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0x320;
    FIELD(uint32_t, self, 0x0c) = 0x258;

    vfirst = FIELD(uint32_t *, esi, 0x04);
    vlast  = FIELD(uint32_t *, esi, 0x08);
    vcap   = FIELD(uint32_t *, esi, 0x0c);
    insert = vlast;

    spare = (int32_t)((uint32_t)vcap - (uint32_t)vlast) >> 2;
    if ((uint32_t)spare >= 1) {
        uint32_t *cur;
        uint32_t *endp;
        uint32_t *p;
        uint32_t count;

        CALL(Vector_CopyDwordsTo, insert, vlast, insert + 1);
        cur = FIELD(uint32_t *, esi, 0x08);
        count = 1u - (uint32_t)((int32_t)((uint32_t)cur - (uint32_t)insert) >> 2);
        CALL(Vector_FillDwords, cur, count, &fill);
        endp = FIELD(uint32_t *, esi, 0x08);
        for (p = insert; p != endp; p++)
            *p = fill;
        cur = FIELD(uint32_t *, esi, 0x08);
        FIELD(uint32_t *, esi, 0x08) = (uint32_t *)((uint32_t)cur + 4);
    } else {
        uint32_t c18;
        uint32_t sz2;
        uint32_t sum;
        uint32_t amt;
        uint32_t sz;
        uint32_t *newbuf;
        uint32_t *vf;
        uint32_t *vl;
        uint32_t *ptr;

        if (vfirst == 0) {
            c18 = 1;
        } else {
            sz = (uint32_t)((int32_t)((uint32_t)vlast - (uint32_t)vfirst) >> 2);
            c18 = sz;
            if (!(sz > 1u))
                c18 = 1;
        }

        sz2 = CALL(Vector_Size, esi);
        sum = sz2 + c18;
        amt = ((int32_t)sum < 0) ? 0u : sum;
        amt <<= 2;
        newbuf = (uint32_t *)CALL(Mem_Alloc, amt);

        vf = FIELD(uint32_t *, esi, 0x04);
        ptr = (uint32_t *)CALL(Vector_CopyDwordsTo, vf, insert, newbuf);
        CALL(Vector_FillDwords, ptr, 1, &fill);

        vl = FIELD(uint32_t *, esi, 0x08);
        CALL(Vector_CopyDwordsTo, insert, vl, ptr + 1);

        vf = FIELD(uint32_t *, esi, 0x04);
        vl = FIELD(uint32_t *, esi, 0x08);
        CALL(Vector8_DestroyNothing, vf, vl);

        vf = FIELD(uint32_t *, esi, 0x04);
        CALL(Mem_Free, vf);

        FIELD(uint32_t *, esi, 0x0c) = (uint32_t *)((uint32_t)newbuf + sum * 4);
        sz2 = CALL(Vector_Size, esi);
        FIELD(uint32_t *, esi, 0x08) = (uint32_t *)((uint32_t)newbuf + sz2 * 4 + 4);
        FIELD(uint32_t *, esi, 0x04) = newbuf;
    }

    return self;
}
