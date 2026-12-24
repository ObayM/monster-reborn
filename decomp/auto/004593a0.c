#include "../decomp.h"

/* copy-assigns fields and three embedded vectors from another instance */
GAME_FN(0x4593a0, THISCALL, uint32_t, Object_CopyFrom_4593a0, (uint8_t *self, uint8_t *other)) {
    uint32_t src_size, dst_size, dst_cap, n, copy_end, old_end;
    uint32_t src_begin, src_end, dst_begin, src_mid, tmp, ret;

    FIELD(uint32_t, self, 0x10) = FIELD(uint32_t, other, 0x04);
    FIELD(uint32_t, self, 0x14) = FIELD(uint32_t, other, 0x08);
    FIELD(uint32_t, self, 0x18) = FIELD(uint32_t, other, 0x0c);
    FIELD(uint32_t, self, 0x1c) = FIELD(uint32_t, other, 0x10);
    FIELD(uint32_t, self, 0x20) = FIELD(uint32_t, other, 0x14);
    FIELD(uint32_t, self, 0x24) = FIELD(uint32_t, other, 0x18);
    FIELD(uint32_t, self, 0x28) = FIELD(uint32_t, other, 0x1c);
    FIELD(uint32_t, self, 0x2c) = FIELD(uint32_t, other, 0x20);
    FIELD(uint32_t, self, 0x30) = FIELD(uint32_t, other, 0x24);

    if (self + 0x34 != other + 0x28) {
        src_begin = FIELD(uint32_t, other, 0x2c);
        src_size = (src_begin == 0) ? 0
                 : (uint32_t)((int32_t)(FIELD(uint32_t, other, 0x30) - src_begin) >> 2);
        dst_begin = FIELD(uint32_t, self, 0x38);
        dst_size = (dst_begin == 0) ? 0
                 : (uint32_t)((int32_t)(FIELD(uint32_t, self, 0x3c) - dst_begin) >> 2);

        if (src_size > dst_size) {
            n = CALL_THIS(0x44ee10, other + 0x28);
            dst_cap = CALL_THIS(0x45bb00, self + 0x34);
            if (n > dst_cap) {
                CALL_STD(0x45c9d0, FIELD(uint32_t, self, 0x38), FIELD(uint32_t, self, 0x3c));
                CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x38));
                n = CALL_THIS(0x44ee10, other + 0x28);
                if ((int32_t)n < 0) {
                    n = 0;
                }
                tmp = CALL_CDECL(0x54a1d0, n << 2);
                FIELD(uint32_t, self, 0x38) = tmp;
                copy_end = CALL_STD(0x44eeb0, FIELD(uint32_t, other, 0x2c), FIELD(uint32_t, other, 0x30), tmp);
                FIELD(uint32_t, self, 0x3c) = copy_end;
                FIELD(uint32_t, self, 0x40) = copy_end;
            } else {
                dst_size = CALL_THIS(0x44ee10, self + 0x34);
                src_begin = FIELD(uint32_t, other, 0x2c);
                src_mid = src_begin + (dst_size << 2);
                tmp = FIELD(uint32_t, self, 0x38);
                CALL_CDECL(0x564800, src_begin, src_mid, tmp);
                old_end = FIELD(uint32_t, self, 0x3c);
                src_end = FIELD(uint32_t, other, 0x30);
                CALL_STD(0x44eeb0, src_mid, src_end, old_end);
                n = CALL_THIS(0x44ee10, other + 0x28);
                FIELD(uint32_t, self, 0x3c) = FIELD(uint32_t, self, 0x38) + (n << 2);
            }
        } else {
            src_end = FIELD(uint32_t, other, 0x30);
            copy_end = CALL_CDECL(0x564800, FIELD(uint32_t, other, 0x2c), src_end, dst_begin);
            old_end = FIELD(uint32_t, self, 0x3c);
            CALL_STD(0x45c9d0, copy_end, old_end);
            n = CALL_THIS(0x44ee10, other + 0x28);
            FIELD(uint32_t, self, 0x3c) = FIELD(uint32_t, self, 0x38) + (n << 2);
        }
    }

    CALL_THIS(0x45b5d0, self + 0x44, other + 0x38);
    CALL_THIS(0x45b5d0, self + 0x54, other + 0x48);

    FIELD(uint8_t, self, 0x64) = FIELD(uint8_t, other, 0x58);
    FIELD(uint8_t, self, 0x65) = FIELD(uint8_t, other, 0x59);
    FIELD(uint8_t, self, 0x66) = FIELD(uint8_t, other, 0x5a);
    FIELD(uint8_t, self, 0x67) = FIELD(uint8_t, other, 0x5b);
    FIELD(uint32_t, self, 0x68) = FIELD(uint32_t, other, 0x5c);
    FIELD(uint32_t, self, 0x6c) = FIELD(uint32_t, other, 0x60);
    FIELD(uint32_t, self, 0x70) = FIELD(uint32_t, other, 0x64);
    FIELD(uint32_t, self, 0x74) = FIELD(uint32_t, other, 0x68);
    ret = FIELD(uint32_t, other, 0x6c);
    FIELD(uint32_t, self, 0x78) = ret;
    return ret;
}
