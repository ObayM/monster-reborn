#include "../decomp.h"

/* classifies a card against a slot/field state, returning 0 or 1 */
GAME_FN(0x5b32a0, CDECLCALL, uint32_t, sub_5b32a0, (const uint8_t *param_1, const uint8_t *param_2))
{
    uint32_t v;
    uint32_t idx;
    uint32_t r;
    uint32_t w;
    uint32_t id;

    if (param_2 == 0) {
        return 0;
    }
    if (((param_2[2] ^ param_1[2]) & 0x01) == 0) {
        return 0;
    }

    v = CALL_CDECL(0x4022e0, (uint32_t)*(const uint16_t *)param_2) & 0xffff;

    if (v > 0x40f) {
        if (v > 0x46f) {
            if (v != 0x486 && v != 0x609) {
                return 1;
            }
        } else {
            if (v < 0x46e && v != 0x437 && v != 0x446) {
                return 1;
            }
        }
        goto state2;
    }
    if (v == 0x40f) {
        goto state1;
    }
    if (v > 0x3ee) {
        if (v != 0x3ef && v != 0x3f1) {
            return 1;
        }
        if (v == 0x3ef) {
            goto state1;
        }
        goto state2;
    }
    if (v == 0x3ee) {
        return 0;
    }
    if (v > 0x15a) {
        if (v != 0x3ec) {
            return 1;
        }
        goto state2;
    }
    if (v >= 0x156) {
        goto state1;
    }
    if (v < 0x151) {
        return 1;
    }
    if (v <= 0x155) {
        return 0;
    }
    return 1;

state1:
    idx = (uint32_t)(param_1[2] & 0x01);
    if (*(const uint16_t *)(0xa55d64u + 3396u * idx) <= 0x3e8) {
        return 1;
    }
    return 0;

state2:
    r = CALL_CDECL(0x583440, (uint32_t)param_2, 0);
    w = *(const uint16_t *)(0xa55d74u + 144u * ((r >> 8) & 0xff) + 3396u * (r & 1));
    id = CALL_CDECL(0x4022e0, w & 0xfff) & 0xffff;
    if (id == 0x136 || id == 0x405) {
        return 0;
    }
    return 1;
}
