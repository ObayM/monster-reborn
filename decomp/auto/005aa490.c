#include "../decomp.h"

static void NavMv_5aa490(uint32_t s, uint32_t t, uint32_t i) {
    CALL_CDECL(0x5bdbd0, s, t, i);
    CALL_CDECL(0x44ef40, 0);
}

static uint32_t NavCount_5aa490(uint32_t s) {
    return (uint32_t)GAME_VAR(uint16_t, 0xa55d68 + (s & 1) * 0xd44) & 0xff;
}

static void NavDown_5aa490(uint32_t s, uint32_t cur, int32_t idx) {
    uint32_t cnt;
    switch (cur) {
    case 0:
        if (idx < 4) NavMv_5aa490(s, 0, idx + 1); else NavMv_5aa490(s, 0xe, 0);
        break;
    case 5:
        if (idx < 4) NavMv_5aa490(s, 5, idx + 1); else NavMv_5aa490(s, 0xd, 0);
        break;
    case 10: NavMv_5aa490(s, 0, 0); break;
    case 0xb:
        cnt = NavCount_5aa490(s);
        if (cnt == 0) return;
        if (idx < (int32_t)(cnt - 1)) NavMv_5aa490(s, 0xb, idx + 1); else NavMv_5aa490(s, 0xb, 0);
        break;
    case 0xc: NavMv_5aa490(s, 5, 0); break;
    case 0xd: NavMv_5aa490(s, 0xc, 0); break;
    case 0xe:
    case 0xf: NavMv_5aa490(s, 10, 0); break;
    default: break;
    }
}

static void NavUp_5aa490(uint32_t s, uint32_t cur, int32_t idx) {
    uint32_t cnt;
    switch (cur) {
    case 0:
        if (idx < 1) NavMv_5aa490(s, 10, 0); else NavMv_5aa490(s, 0, idx - 1);
        break;
    case 5:
        if (idx < 1) NavMv_5aa490(s, 0xc, 0); else NavMv_5aa490(s, 5, idx - 1);
        break;
    case 10: NavMv_5aa490(s, 0xe, 0); break;
    case 0xb:
        cnt = NavCount_5aa490(s);
        if (cnt == 0) return;
        if (idx > 0) NavMv_5aa490(s, 0xb, idx - 1); else NavMv_5aa490(s, 0xb, cnt - 1);
        break;
    case 0xc: NavMv_5aa490(s, 0xd, 0); break;
    case 0xd: NavMv_5aa490(s, 5, 4); break;
    case 0xe:
    case 0xf: NavMv_5aa490(s, 0, 4); break;
    default: break;
    }
}

static void NavA_5aa490(uint32_t s, uint32_t cur, uint32_t idx) {
    uint32_t r;
    switch (cur) {
    case 0: NavMv_5aa490(s, 5, idx); break;
    case 5:
        r = CALL_CDECL(0x5bf300, s, 5, idx, s, 0xb);
        NavMv_5aa490(s, 0xb, r);
        break;
    case 10: NavMv_5aa490(s, 0xc, 0); break;
    case 0xb:
        r = CALL_CDECL(0x5bf300, s, 0xb, idx, 1 - s, 0xb);
        NavMv_5aa490(1 - s, 0xb, r);
        break;
    case 0xc:
        r = CALL_CDECL(0x5bf300, s, 0xc, idx, s, 0xb);
        NavMv_5aa490(s, 0xb, r);
        break;
    case 0xd:
        r = CALL_CDECL(0x5bf300, s, 0xd, idx, s, 0xb);
        NavMv_5aa490(s, 0xb, r);
        break;
    case 0xe: NavMv_5aa490(s, 0xd, 0); break;
    case 0xf: NavMv_5aa490(s, 0xe, 0); break;
    default: break;
    }
}

static void NavB_5aa490(uint32_t s, uint32_t cur, uint32_t idx) {
    uint32_t r;
    switch (cur) {
    case 0: NavMv_5aa490(1 - s, 0, 4 - idx); break;
    case 5: NavMv_5aa490(s, 0, idx); break;
    case 10: NavMv_5aa490(1 - s, 0xf, 0); break;
    case 0xb:
        r = CALL_CDECL(0x5bf300, s, 0xb, idx, s, 5);
        NavMv_5aa490(s, 5, r);
        break;
    case 0xc: NavMv_5aa490(s, 10, 0); break;
    case 0xd: NavMv_5aa490(s, 0xe, 0); break;
    case 0xe: NavMv_5aa490(s, 0xf, 0); break;
    case 0xf: NavMv_5aa490(1 - s, 10, 0); break;
    default: break;
    }
}

/* menu cursor navigation / input handler */
GAME_FN(0x5aa490, CDECLCALL, uint32_t, sub_5aa490_5aa490, (void)) {
    uint32_t flags = GAME_VAR(uint32_t, 0xa54e54);
    uint32_t cur = GAME_VAR(uint32_t, 0xa55048);
    uint32_t side = GAME_VAR(uint32_t, 0xa55044);
    uint32_t idx = GAME_VAR(uint32_t, 0xa5504c);
    uint32_t lc4;
    uint32_t local_8;

    if (CALL_CDECL(0x5bee70) != 0) {
        side = GAME_VAR(uint32_t, 0xa55050);
        cur = GAME_VAR(uint32_t, 0xa55054);
        idx = GAME_VAR(uint32_t, 0xa55058);
    }
    lc4 = (side == (uint32_t)((uint8_t)~GAME_VAR(uint8_t, 0xa54e5c) & 1)) ? 1 : 0;
    GAME_VAR(uint8_t, 0xa55040) |= 1;

    if (CALL_CDECL(0x44b980) == 0) {
        if (flags & 0x10000) {
            if (cur == 0xd) side ^= 1;
            CALL_CDECL(0x5bdbd0, side, 0xd, 0);
            return 0;
        }
        if (flags & 0x20000) {
            if (cur == 0xe) side ^= 1;
            CALL_CDECL(0x5bdbd0, side, 0xe, 0);
            return 0;
        }
        if (flags & 0x40000) {
            if (cur == 0xc) side ^= 1;
            CALL_CDECL(0x5bdbd0, side, 0xc, 0);
            return 0;
        }
        if (flags & 0x80000) {
            if (cur == 0xf) side ^= 1;
            CALL_CDECL(0x5bdbd0, side, 0xf, 0);
            return 0;
        }
    } else {
        uint32_t r = CALL_CDECL(0x48dd20, 0);
        if (r == 0 && (flags & 0xfff0000) != 0) {
            local_8 = 0;
            if ((flags & 0x10000) == 0) {
                uint32_t v;
                do {
                    local_8++;
                    v = flags >> (local_8 & 31);
                } while ((v & 0x10000) == 0);
            }
            if (CALL_CDECL(0x479b30) != 0) local_8 += 0xc;
            r = CALL_CDECL(0x402560, (local_8 & 0xffff) + 0x9c4);
            CALL_CDECL(0x48dd00, 0, r);
            CALL_CDECL(0x5bd090, 0xf006, (uint32_t)&local_8, 2);
        }
    }

    if (flags & 0x20) {
        if (lc4 == 0) NavUp_5aa490(side, cur, (int32_t)idx);
        else NavDown_5aa490(side, cur, (int32_t)idx);
        return 0;
    }
    if (flags & 0x10) {
        if (lc4 == 0) NavDown_5aa490(side, cur, (int32_t)idx);
        else NavUp_5aa490(side, cur, (int32_t)idx);
        return 0;
    }
    if (flags & 0x40) {
        if (lc4 == 0) NavB_5aa490(side, cur, idx);
        else NavA_5aa490(side, cur, idx);
        return 0;
    }
    if (flags & 0x80) {
        if (lc4 == 0) NavA_5aa490(side, cur, idx);
        else NavB_5aa490(side, cur, idx);
        return 0;
    }
    return 0;
}
