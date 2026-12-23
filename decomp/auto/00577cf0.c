#include "../decomp.h"

/* card-action handler: posts events, updates card state, and dispatches by card id */
GAME_FN(0x577cf0, CDECLCALL, uint32_t, sub_577cf0, (uint32_t param_1, int32_t param_2, uint32_t *param_3, int32_t param_4, uint32_t param_5)) {
    uint32_t val;
    uint32_t id;

    val = *param_3;
    if ((val & 0xfffu) == 0) return val;
    if (param_2 >= 5) return val;

    id = (uint16_t)CALL_CDECL(0x4022e0, val & 0xfffu);
    if (id >= 0x780u) {
        id = (uint16_t)CALL_CDECL(0x4022e0, (*param_3) & 0xfffu);
        if (id <= 0x783u) {
            uint32_t p1 = (param_1 != 0) ? 0x807cu : 0x7cu;
            CALL_CDECL(0x5b9170, p1, (uint32_t)param_2, 0u, (uint32_t)(param_4 != 0));
            goto L_f98;
        }
    }

    if (CALL_CDECL(0x5699c0, 0x453u) != 0) {
        uint32_t p1 = (param_1 != 0) ? 0x807cu : 0x7cu;
        CALL_CDECL(0x5b9170, p1, (uint32_t)param_2, 1u, (uint32_t)(param_4 != 0));
        goto L_f98;
    }

    {
        uint32_t p1 = (param_1 != 0) ? 0x807cu : 0x7cu;
        CALL_CDECL(0x5b9170, p1, (uint32_t)param_2, 0u, (uint32_t)(param_4 != 0));
    }
    CALL_CDECL(0x59d6e0, ((*param_3) >> 12) & 1u, 1u);
    id = (uint16_t)CALL_CDECL(0x4022e0, (*param_3) & 0xfffu);

    if (id > 0x454u) goto L_e7f;
    if (id == 0x454u) goto L_ec9;
    if (id > 0x1cdu) goto L_e59;
    if (id == 0x1cdu) goto L_ea5;
    if (id > 0x136u) goto L_e3b;
    if (id == 0x136u) goto L_ec9;
    if (id == 0x2fu) goto L_ec9;
    if (id == 0x12fu) goto L_ec9;
    goto L_f98;

L_e3b:
    if (id < 0x138u) goto L_f98;
    if (id <= 0x139u) goto L_ec9;
    if (id == 0x140u) goto L_ec9;
    goto L_f98;

L_e59:
    if (id > 0x412u) goto L_e73;
    if (id == 0x412u) goto L_ec9;
    if (id - 0x1deu == 0) goto L_ec9;
    if (id - 0x1deu - 0x5fu == 0) goto L_ec9;
    goto L_f98;

L_e73:
    if (id == 0x414u) goto L_ec9;
    goto L_f98;

L_e7f:
    if (id > 0x463u) goto L_eb0;
    if (id == 0x463u) goto L_ec9;
    {
        uint32_t t = id - 0x456u;
        if (t > 0x0au) goto L_f98;
        switch (id) {
        case 0x456: case 0x45a: case 0x45b: case 0x45d: case 0x45f: case 0x460:
            goto L_ec9;
        case 0x45c:
            goto L_ea5;
        default:
            goto L_f98;
        }
    }

L_eb0:
    if (id > 0x57du) goto L_f0a;
    if (id == 0x57du) goto L_ec9;
    if (id - 0x4dau == 0) goto L_ec9;
    if (id - 0x4dau - 0xfu != 0) goto L_f98;
    goto L_ec9;

L_f0a:
    if (id != 0x5eau) goto L_f98;
    {
        uint32_t bit12, cnt, clval;
        val = *param_3;
        bit12 = (val >> 12) & 1u;
        if (param_1 != bit12) goto L_f98;
        if (param_4 == 0) goto L_f98;
        cnt = bit12 + ((val >> 24) & 0x7fu) * 2u;
        if (CALL_CDECL(0x56b440, val & 0xfffu, cnt) != 0) goto L_f98;
        val = *param_3;
        cnt = ((val >> 12) & 1u) + ((val >> 24) & 0x7fu) * 2u;
        CALL_CDECL(0x5783c0, param_1, 0xeu, val & 0xfffu, cnt);
        val = *param_3;
        clval = ((((val >> 24) & 0x7fu) * 2u) + ((val >> 12) & 1u)) & 0xffu;
        CALL_CDECL(0x579790, param_1, val & 0xfffu, (clval << 8) | 3u);
        goto L_f98;
    }

L_ea5:
    if (*(uint8_t *)((uint8_t *)param_3 + 7) & 2u) goto L_f98;
    goto L_ec9;

L_ec9:
    {
        uint32_t arg1, arg2;
        val = *param_3;
        arg1 = ((val & 0xfffff549u) << 19) | (val & 0xfffu) | 0x2a4e0000u;
        arg2 = ((val >> 12) & 1u) + ((val >> 24) & 0x7fu) * 2u;
        CALL_CDECL(0x5ba490, arg1, arg2, param_5);
    }
    goto L_f98;

L_f98:
    val = *param_3;
    if ((uint16_t)CALL_CDECL(0x4022e0, val & 0xfffu) == 0x4d9u) {
        uint32_t arg1, arg2;
        val = *param_3;
        arg1 = (val & 0xfffu) | (param_1 << 31) | 0x2a5f0000u;
        arg2 = ((val >> 12) & 1u) + ((val >> 24) & 0x7fu) * 2u;
        CALL_CDECL(0x5ba490, arg1, arg2, param_5);
    }
    CALL_CDECL(0x598590, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1u), 0x15u, param_5);
    return CALL_CDECL(0x577280, param_3, param_1, (uint32_t)param_2, (uint32_t)(param_4 != 0) + 6u);
}
