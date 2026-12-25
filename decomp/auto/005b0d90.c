#include "../decomp.h"

/* evaluates candidates for a slot and fills a 4-byte result record at out; returns whether the record is valid */
GAME_FN(0x5b0d90, CDECLCALL, uint32_t, sub_5b0d90, (uint32_t p1, uint32_t p2, uint32_t p3, uint16_t *out)) {
    uint32_t buf = p1;
    int32_t i;
    uint32_t inv;

    if (CALL(Monster_CanHitPlayer, p1, p2) != 0 || CALL(Monster_AttacksDirectly, p1, p2) != 0) {
        uint16_t r;
        if (CALL(Card_CheckCondition_5b05a0, p1, p2, 5, p3) == 0) {
            return 0;
        }
        *(uint8_t *)out |= 2;
        r = (uint16_t)CALL(Monster_Attack, p1, p2);
        out[0] = (uint16_t)(((p2 & 7) << 4) | (out[0] & 0xf38f));
        out[1] = r;
        return (int16_t)r > 0;
    }

    out[0] = out[0] & 0xfff5;
    out[1] = 0;
    inv = 1 - p1;
    for (i = 0; i < 5; i++) {
        uint16_t cur;
        int doCopy;

        if (CALL(Monster_CanFight, p1, p2, inv, i) == 0) continue;
        if (CALL(Card_CheckCondition_5b05a0, p1, p2, i, p3) == 0) continue;
        CALL(sub_5b0f40, p1, p2, i, &buf);
        if ((buf & 8) == 0) continue;

        cur = out[0];
        if ((cur & 8) == 0) {
            doCopy = 1;
        } else {
            int16_t nh = (int16_t)(buf >> 16);
            int16_t oh = (int16_t)out[1];
            if (nh > oh) {
                doCopy = 1;
            } else if (nh != oh) {
                continue;
            } else {
                uint32_t idx = (buf >> 7) & 7;
                uint32_t side = (-1u - p1) & 1;
                if ((GAME_VAR(uint8_t, Place_Flags + idx * 0x90 + side * 0xd44) & 2) == 0) {
                    doCopy = 1;
                } else {
                    int32_t a = (int32_t)CALL(Monster_Defense, inv, idx);
                    int32_t b = (int32_t)CALL(Monster_Defense, inv, (uint32_t)((cur >> 7) & 7));
                    if (a <= b) continue;
                    doCopy = 1;
                }
            }
        }
        if (doCopy) {
            CALL(MemCopy_5bde10, out, &buf, 4);
        }
    }
    return (*(uint8_t *)out >> 3) & 1;
}
