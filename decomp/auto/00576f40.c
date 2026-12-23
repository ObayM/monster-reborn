#include "../decomp.h"

/* resolves a card identifier plus per-card bitfield into a result code, with several special cases */
GAME_FN(0x576f40, CDECLCALL, uint32_t, sub_576f40_576f40, (uint32_t param_1, uint32_t *param_2)) {
    uint32_t P1 = param_1;
    uint32_t idx = *param_2 & 0xfff;
    uint32_t uVar7 = (P1 >> 8) & 1;
    uint32_t local0 = (P1 >> 14) & 1;
    uint32_t local1 = (P1 >> 9) & 0xf;
    uint32_t local2 = (((P1 >> 9) ^ P1) >> 8) & 1;
    uint32_t uVar5 = (~P1 >> 22) & 1;
    uint32_t uVar3 = ((P1 & 0x3c0000) == 0x380000) ? 1 : 0;
    uint32_t r, eax;

    r = CALL_CDECL(0x4022e0, idx);
    if ((uint16_t)r >= 0x780) {
        r = CALL_CDECL(0x4022e0, idx);
        if ((uint16_t)r <= 0x783)
            return r;
    }
    r = CALL_CDECL(0x4022e0, idx) & 0xffff;
    eax = r;

    if ((int32_t)r > 0x456) goto L_gt456;
    if (r == 0x456) return eax;
    if ((int32_t)r > 0x1cd) goto L_gt1cd;
    if (r == 0x1cd) goto L_caseD2;
    if ((int32_t)r > 0x136) goto L_57701d;
    if (r == 0x136 || r == 0x2f || r == 0x12f) goto L_common;
    return eax;

L_57701d:
    if ((int32_t)r < 0x138) return eax;
    if ((int32_t)r <= 0x139) goto L_common;
    if (r == 0x140) goto L_common;
    return eax;

L_gt1cd:
    if ((int32_t)r > 0x412) {
        eax = r - 0x414;
        return eax;
    }
    if (r == 0x412 || r == 0x1de) goto L_77209;
    eax = r - 0x23d;
    if (eax != 0) return eax;
    goto L_common;

L_gt456:
    if ((int32_t)r > 0x4d9) goto L_gt4d9;
    if (r == 0x4d9) goto L_4d9;
    eax = r - 0x45a;
    if (eax > 9u) return eax;
    if (eax == 2) goto L_caseD2;
    return eax;

L_gt4d9:
    if ((int32_t)r > 0x57d) {
        if (r != 0x5ea) return eax;
        goto L_5ea;
    }
    if (r == 0x57d) return eax;
    eax = r - 0x4da;
    if (eax == 0) goto L_77209;
    eax = eax - 0xf;
    if (eax != 0) return eax;
    goto L_common;

L_caseD2:
    if (uVar5 == 0) return eax;
    eax = uVar3;
    if (eax == 0) return 0;
    if (*(uint8_t *)((uint8_t *)param_2 + 7) & 2) return eax;
    goto L_77211;

L_77209:
    eax = uVar3;
    if (eax == 0) return 0;
    goto L_77211;

L_common:
    if (uVar5 == 0) return eax;
    eax = uVar3;
    if (eax == 0) return 0;
    goto L_77211;

L_4d9: {
    uint32_t p2, a1, a2;
    eax = local0;
    if (eax == 0) return 0;
    p2 = *param_2;
    a1 = (uVar7 << 31) | idx | 0x385f0000u;
    a2 = ((p2 >> 12) & 1) + ((p2 >> 24) & 0x7f) * 2;
    return CALL_CDECL(0x5ba490, a1, a2, P1);
}

L_5ea: {
    uint32_t p2, bit12, cnt, res;
    p2 = *param_2;
    bit12 = (p2 >> 12) & 1;
    eax = bit12;
    if (uVar7 != bit12) return eax;
    if ((int32_t)local1 >= 5) return eax;
    if (local0 == 0) return eax;
    if (uVar3 == 0) return eax;
    if (local2 == 0) return eax;
    cnt = bit12 + ((p2 >> 24) & 0x7f) * 2;
    res = CALL_CDECL(0x56b440, idx, cnt);
    if (res != 0) return res;
    p2 = *param_2;
    bit12 = (p2 >> 12) & 1;
    cnt = bit12 + ((p2 >> 24) & 0x7f) * 2;
    CALL_CDECL(0x5783c0, bit12, 0xe, idx, cnt);
    p2 = *param_2;
    {
        uint32_t v = ((((p2 >> 24) & 0x7f) << 1) + ((p2 >> 12) & 1)) & 0xff;
        uint32_t arg3 = (v << 8) | 3;
        return CALL_THIS(0x579790, v, uVar7, idx, arg3);
    }
}

L_77211: {
    uint32_t p2 = *param_2;
    uint32_t a1 = (((p2 & 0xfffff709u) << 19) | (idx & 0xffff) | 0x384e0000u);
    uint32_t a2 = ((p2 >> 12) & 1) + ((p2 >> 24) & 0x7f) * 2;
    return CALL_CDECL(0x5ba490, a1, a2, P1);
}
}
