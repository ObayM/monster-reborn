#include "../decomp.h"

/* Reads tags and letters up to this position, 1 if the text has an error. */
GAME_FN(0x563f70, THISCALL, int32_t, Text_SkipTo, (uint8_t *self, int32_t param_2))
{
    uint8_t *p = self;
    uint32_t *local_slot = (uint32_t *)((uint8_t *)guest_frame() + 0xc);

    *local_slot = (uint32_t)self;

    FIELD(uint32_t, p, 0x80) = FIELD(uint32_t, p, 0x10);
    FIELD(uint32_t, p, 0x84) = FIELD(uint32_t, p, 0x14);
    FIELD(uint32_t, p, 0x88) = FIELD(uint32_t, p, 0x18);
    FIELD(uint32_t, p, 0x8c) = FIELD(uint32_t, p, 0x1c);
    FIELD(uint32_t, p, 0x90) = FIELD(uint32_t, p, 0x20);
    FIELD(uint32_t, p, 0x94) = FIELD(uint32_t, p, 0x24);
    FIELD(uint32_t, p, 0x98) = FIELD(uint32_t, p, 0x28);
    FIELD(uint32_t, p, 0x9c) = FIELD(uint32_t, p, 0x2c);
    FIELD(uint32_t, p, 0xa0) = FIELD(uint32_t, p, 0x30);

    CALL(Vector_AssignDwords, p + 0xa4, p + 0x34);
    CALL(Vector_AssignDwords, p + 0xb4, p + 0x44);
    CALL(Vector_AssignDwords, p + 0xc4, p + 0x54);

    FIELD(uint8_t, p, 0xd4) = FIELD(uint8_t, p, 0x64);
    FIELD(uint8_t, p, 0xd5) = FIELD(uint8_t, p, 0x65);
    FIELD(uint8_t, p, 0xd6) = FIELD(uint8_t, p, 0x66);
    FIELD(uint8_t, p, 0xd7) = FIELD(uint8_t, p, 0x67);
    FIELD(uint32_t, p, 0xd8) = FIELD(uint32_t, p, 0x68);
    FIELD(uint32_t, p, 0xdc) = FIELD(uint32_t, p, 0x6c);
    FIELD(uint32_t, p, 0xe0) = FIELD(uint32_t, p, 0x70);
    FIELD(uint32_t, p, 0xe4) = FIELD(uint32_t, p, 0x74);
    FIELD(uint32_t, p, 0xe8) = FIELD(uint32_t, p, 0x78);

    CALL(TextStyle_SetPosition, p + 0x7c, 0);

    if ((int32_t)CALL(TextStyle_GetPosition, p + 0x7c) < param_2) {
        for (;;) {
            if ((int32_t)CALL(TextParser_NextToken, self, local_slot) == 3)
                return 1;
            if (!((int32_t)CALL(TextStyle_GetPosition, p + 0x7c) < param_2))
                break;
        }
    }

    FIELD(uint32_t, p, 0x10) = FIELD(uint32_t, p, 0x80);
    FIELD(uint32_t, p, 0x14) = FIELD(uint32_t, p, 0x84);
    FIELD(uint32_t, p, 0x18) = FIELD(uint32_t, p, 0x88);
    FIELD(uint32_t, p, 0x1c) = FIELD(uint32_t, p, 0x8c);
    FIELD(uint32_t, p, 0x20) = FIELD(uint32_t, p, 0x90);
    FIELD(uint32_t, p, 0x24) = FIELD(uint32_t, p, 0x94);
    FIELD(uint32_t, p, 0x28) = FIELD(uint32_t, p, 0x98);
    FIELD(uint32_t, p, 0x2c) = FIELD(uint32_t, p, 0x9c);
    FIELD(uint32_t, p, 0x30) = FIELD(uint32_t, p, 0xa0);

    if (p + 0x34 != p + 0xa4) {
        uint32_t sz_backup = CALL(Vector_Size, p + 0xa4);
        uint32_t sz_dest = CALL(Vector_Size, p + 0x34);
        if (sz_backup > sz_dest) {
            uint32_t sz_b = CALL(Vector_Size, p + 0xa4);
            uint32_t cap = CALL(Vector_Capacity, p + 0x34);
            if (sz_b > cap) {
                CALL_THIS(AT_Vector8_DestroyNothing, p + 0x34, FIELD(uint32_t, p, 0x38), FIELD(uint32_t, p, 0x3c));
                uint32_t buf = FIELD(uint32_t, p, 0x38);
                CALL(Mem_Free, buf);
                int32_t sz = (int32_t)CALL(Vector_Size, p + 0xa4);
                if (sz < 0)
                    sz = 0;
                uint32_t newbuf = CALL(Mem_Alloc, (uint32_t)sz * 4u);
                FIELD(uint32_t, p, 0x38) = newbuf;
                uint32_t blast = FIELD(uint32_t, p, 0xac);
                uint32_t bfirst = FIELD(uint32_t, p, 0xa8);
                uint32_t endp = CALL(Vector_CopyDwordsTo, bfirst, blast, newbuf);
                FIELD(uint32_t, p, 0x3c) = endp;
                FIELD(uint32_t, p, 0x40) = endp;
            } else {
                uint32_t bf1 = FIELD(uint32_t, p, 0xa8);
                int32_t ds = (int32_t)CALL(Vector_Size, p + 0x34);
                uint32_t split = bf1 + (uint32_t)ds * 4u;
                uint32_t bf2 = FIELD(uint32_t, p, 0xa8);
                CALL(Vector_CopyDwords, bf2, split, FIELD(uint32_t, p, 0x38));
                uint32_t dlast = FIELD(uint32_t, p, 0x3c);
                uint32_t blast = FIELD(uint32_t, p, 0xac);
                CALL(Vector_CopyDwordsTo, split, blast, dlast);
                int32_t s = (int32_t)CALL(Vector_Size, p + 0xa4);
                FIELD(uint32_t, p, 0x3c) = FIELD(uint32_t, p, 0x38) + (uint32_t)s * 4u;
            }
        } else {
            uint32_t endp = CALL(Vector_CopyDwords, FIELD(uint32_t, p, 0xa8), FIELD(uint32_t, p, 0xac), FIELD(uint32_t, p, 0x38));
            uint32_t dlast = FIELD(uint32_t, p, 0x3c);
            CALL_THIS(AT_Vector8_DestroyNothing, p + 0x34, endp, dlast);
            int32_t s = (int32_t)CALL(Vector_Size, p + 0xa4);
            FIELD(uint32_t, p, 0x3c) = FIELD(uint32_t, p, 0x38) + (uint32_t)s * 4u;
        }
    }

    CALL(Vector_AssignDwords, p + 0x44, p + 0xb4);
    CALL(Vector_AssignDwords, p + 0x54, p + 0xc4);

    FIELD(uint8_t, p, 0x64) = FIELD(uint8_t, p, 0xd4);
    FIELD(uint8_t, p, 0x65) = FIELD(uint8_t, p, 0xd5);
    FIELD(uint8_t, p, 0x66) = FIELD(uint8_t, p, 0xd6);
    FIELD(uint8_t, p, 0x67) = FIELD(uint8_t, p, 0xd7);
    FIELD(uint32_t, p, 0x68) = FIELD(uint32_t, p, 0xd8);
    FIELD(uint32_t, p, 0x6c) = FIELD(uint32_t, p, 0xdc);
    FIELD(uint32_t, p, 0x70) = FIELD(uint32_t, p, 0xe0);
    FIELD(uint32_t, p, 0x74) = FIELD(uint32_t, p, 0xe4);
    FIELD(uint32_t, p, 0x78) = FIELD(uint32_t, p, 0xe8);

    return 0;
}
