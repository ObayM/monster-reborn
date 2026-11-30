#include "../decomp.h"

#define W802   GAME_VAR(uint16_t, 0xa57802)
#define W804   GAME_VAR(uint16_t, 0xa57804)
#define D804   GAME_VAR(uint32_t, 0xa57804)
#define W808   GAME_VAR(uint16_t, 0xa57808)
#define B808   GAME_VAR(uint8_t,  0xa57808)
#define B809   GAME_VAR(uint8_t,  0xa57809)
#define D808   GAME_VAR(uint32_t, 0xa57808)
#define B80A   GAME_VAR(uint8_t,  0xa5780a)
#define W80A   GAME_VAR(uint16_t, 0xa5780a)
#define B80B   GAME_VAR(uint8_t,  0xa5780b)
#define B80C   GAME_VAR(uint8_t,  0xa5780c)
#define D80C   GAME_VAR(uint32_t, 0xa5780c)
#define B80E   GAME_VAR(uint8_t,  0xa5780e)
#define D54E54 GAME_VAR(uint32_t, 0xa54e54)
#define B54E5C GAME_VAR(uint8_t,  0xa54e5c)
#define D55080 GAME_VAR(uint32_t, 0xa55080)
#define D55044 GAME_VAR(uint32_t, 0xa55044)
#define D55048 GAME_VAR(uint32_t, 0xa55048)
#define D5504C GAME_VAR(uint32_t, 0xa5504c)
#define W558B4 GAME_VAR(uint16_t, 0xa558b4)
#define PLAYER ((uint32_t)(B80B & 1))

static void St_Adv_59df40(void) {
    uint32_t v = D808;
    uint32_t lo = B808;
    W808 = (uint16_t)(((v & 0xff00) + 0x100) ^ lo);
}
static void St_Set_59df40(uint32_t s) {
    uint32_t lo = B808;
    W808 = (uint16_t)(lo | (s << 8));
}
static void St_Back_59df40(void) {
    uint32_t lo = (uint8_t)~B808;
    uint32_t v = D808;
    W808 = (uint16_t)(lo ^ ((v & 0xff00) - 1));
}
static uint32_t Side_Bit_59df40(void) {
    uint32_t x = (B54E5C >> 1) & 3;
    return (x >> (B80B & 1)) & 1;
}
static void Set80_A_59df40(void) {
    uint32_t a = D55044, c = D5504C, e = D55080;
    uint32_t t = (((a & 1) << 12) | (c & 7)) | 0x200;
    D55080 = (t << 16) | (e & 0xeff8ffff);
}
static void Set80_B_59df40(void) {
    uint32_t a = D55044, c = D5504C, e = D55080;
    uint32_t t = (((a & 1) << 10) | (c & 7)) | 0x80;
    D55080 = (t << 19) | (e & 0xdfc7ffff);
}

/* Duel state machine step: handles the current action state (summon/set/attack/etc.) */
GAME_FN(0x59df40, CDECLCALL, uint32_t, Duel_StateStep_59df40, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    char buf100[256];
    char buf200[256];
    uint8_t sb[24];
    uint32_t st, id, t, p, r, a, b, c, e, flags, ph, v, n, msg, w, w2;
    uint32_t side, idx, base, pp, cc, ee, q, off, flag, k, cnt;
    int32_t i, j;

    st = B809;
    switch (st) {
    case 0:
        e = D55080;
        B80A = 0;
        D55080 = e & 0xf1ffffff;
        id = CALL_CDECL(0x4022e0, (uint32_t)W802) & 0xffff;
        if (id > 0x4e2) {
            if (id > 0x546) {
                if (id >= 0x5ea && id <= 0x5ef) { St_Set_59df40(0x32); return 0; }
            } else if (id == 0x546) {
                ph = (D804 >> 3) & 0xf;
                if (ph >= 10 && ph <= 11) {
                    r = CALL_CDECL(0x56a030, PLAYER, 0, param_1);
                    CALL_CDECL(0x5adbf0, PLAYER, (uint32_t)B80C, r, 0, param_1);
                    goto L_ret1;
                }
            } else if (id == 0x4e9) { St_Set_59df40(0x50); return 0; }
        } else {
            if (id == 0x4e2) { St_Set_59df40(0x5a); return 0; }
            if (id > 0x175) {
                if (id == 0x34d) { St_Set_59df40(0x28); return 0; }
            } else if (id == 0x175) {
                St_Set_59df40(0x1e); return 0;
            } else if (id >= 0x37 && (id <= 0x38 || id == 0x42)) {
                St_Set_59df40(0x14); return 0;
            }
        }
        t = CALL_CDECL(0x4026c0, (uint32_t)W802) & 0xffff;
        if (t > 6) { St_Set_59df40(1); return 0; }
        if (t >= 5) { St_Set_59df40(10); return 0; }
        if (param_2 == 0) {
            r = CALL_CDECL(0x56a030, PLAYER, 0, param_1);
            CALL_CDECL(0x5ad740, PLAYER, (uint32_t)B80C, r, 0, param_1);
            if (param_3) CALL_CDECL(0x579930, PLAYER, 0x11, 1);
        } else {
            r = CALL_CDECL(0x56a030, PLAYER, 0, param_1);
            CALL_CDECL(0x5adbf0, PLAYER, (uint32_t)B80C, r, 0, param_1);
        }
        if ((uint16_t)CALL_CDECL(0x4022e0, (uint32_t)W802) == 0x5f0) {
            ph = (D804 >> 3) & 0xf;
            if (ph >= 10 && ph <= 11
                && CALL_CDECL(0x599e30, 1 - PLAYER, 0x5f0, 0) != 0
                && (int32_t)CALL_CDECL(0x56a000, 1 - PLAYER) > 0
                && CALL_CDECL(0x570b40, 1 - PLAYER) != 0) {
                r = CALL_CDECL(0x56a030, PLAYER, (uint32_t)B80E);
                a = (uint32_t)W80A;
                b = (((r & 0x1f) | ((a & 0xff00) << 7)) | 0x20) << 16 | (uint32_t)W802;
                CALL_CDECL(0x5ba860, b, (uint32_t)B80E);
            }
        }
        goto L_ret1;

    case 1:
        if (!Side_Bit_59df40()) {
            CALL_CDECL(0x5bf800, GAME_VAR(uint32_t, 0x5efa34));
            CALL_CDECL(0x5bf9a0, 1, 0);
            goto L_adv0;
        }
        p = PLAYER;
        b = CALL_CDECL(0x5aed60, p, 0xffffffff, (uint32_t)(param_2 == 0));
        a = CALL_CDECL(0x5aed60, p, b, (uint32_t)(param_2 == 0));
        if (b == 0xffffffff || a == 0xffffffff) goto L_clr0;
        t = ((((a & 1) << 1) | (b & 1)) << 9) | ((a >> 8) & 7);
        t |= 0xc0;
        t = (t << 3) | ((b >> 8) & 7);
        D55080 = (t << 16) | (D55080 & 0xcfc0ffff);
        goto L_setF;

    case 2:
        if (W558B4 == 0) goto L_clr0;
        St_Adv_59df40();
        /* fallthrough */
    case 3:
        if (D54E54 & 0x102) {
            CALL_CDECL(0x486d20);
            St_Set_59df40(1);
            return 0;
        }
        if (!CALL_CDECL(0x5aa440, 0xf000f0)) return 0;
        if (!CALL_CDECL(0x56a0d0, PLAYER, D55044, D5504C)) {
            if (param_2 == 0) return 0;
            if (!CALL_CDECL(0x56a140, PLAYER, D55044, D5504C)) return 0;
        }
        if (!CALL_CDECL(0x56a000, PLAYER)) {
            if (D55044 != PLAYER) return 0;
            if (!CALL_CDECL(0x569e10, D55044, D5504C)) return 0;
        }
        if (!CALL_CDECL(0x5aa480)) return 0;
        CALL_CDECL(0x44ef40, 1);
        CALL_CDECL(0x486ca0, D55044, D55048 + D5504C);
        Set80_A_59df40();
        goto L_adv0;

    case 4:
        St_Adv_59df40();
        /* fallthrough */
    case 5:
        if (D54E54 & 0x102) {
            CALL_CDECL(0x486d20);
            St_Set_59df40(1);
            return 0;
        }
        if (!CALL_CDECL(0x5aa440, 0xf000f0)) return 0;
        e = D55080;
        if (D55044 == ((e >> 28) & 1) && D5504C == ((e >> 16) & 7)) return 0;
        if (!CALL_CDECL(0x56a0d0, PLAYER, D55044, D5504C)) {
            if (param_2 == 0) return 0;
            if (!CALL_CDECL(0x56a140, PLAYER, D55044, D5504C)) return 0;
        }
        if (!CALL_CDECL(0x5aa480)) return 0;
        CALL_CDECL(0x44ef40, 1);
        CALL_CDECL(0x486ca0, D55044, D55048 + D5504C);
        Set80_B_59df40();
        goto L_setF;

    case 10:
        if (Side_Bit_59df40()) {
            a = CALL_CDECL(0x5aed60, PLAYER, 0xffffffff, (uint32_t)(param_2 == 0));
            if (a == 0xffffffff) goto L_clr0;
            t = (((a >> 8) & 7) | ((a & 1) << 12)) | 0x200;
            D55080 = (t << 16) | (D55080 & 0xeff8ffff);
            goto L_setF;
        }
        CALL_CDECL(0x5bf800, GAME_VAR(uint32_t, 0x5efa30));
        CALL_CDECL(0x5bf9a0, 1, 0);
        goto L_adv0;

    case 0xb:
        if (W558B4 == 0) goto L_clr0;
        if (D54E54 & 0x102) {
            CALL_CDECL(0x486d20);
            St_Set_59df40(10);
            return 0;
        }
        if (!CALL_CDECL(0x5aa440, 0xf000f0)) return 0;
        if (!CALL_CDECL(0x56a0d0, PLAYER, D55044, D5504C)) {
            if (param_2 == 0) return 0;
            if (!CALL_CDECL(0x56a140, PLAYER, D55044, D5504C)) return 0;
        }
        if (!CALL_CDECL(0x56a000, PLAYER)) {
            if (D55044 != PLAYER) return 0;
            r = CALL_CDECL(0x569e10, D55044, D5504C);
            goto L_59ebe9;
        }
        goto L_59ebf0;

    case 0xf: {
        uint32_t e12;
        e = D55080;
        flags = ((e >> 4) & 0x800000) + ((e >> 10) & 0x100000) + ((e >> 6) & 0x70000);
        {
            uint32_t cx = e >> 11;
            flags |= ((e >> 17) & 0x1000) + (cx & 0x700) + (cx & 0x8000);
        }
        e12 = (e >> 16) & 7;
        flags |= ((e >> 24) & 0x10) + (e12 + ((e >> 18) & 0x80));
        if ((e & 0x2000000) && (((e >> 28) & 1) == PLAYER)
            && CALL_CDECL(0x569e10, PLAYER, e12)) {
            v = (D55080 >> 16) & 7;
        } else if ((D55080 & 0x4000000) && (((D55080 >> 29) & 1) == PLAYER)
                   && CALL_CDECL(0x569e10, PLAYER, (D55080 >> 19) & 7)) {
            v = (D55080 >> 19) & 7;
        } else if ((D55080 & 0x8000000) && (((D55080 >> 30) & 1) == PLAYER)
                   && CALL_CDECL(0x569e10, PLAYER, (D55080 >> 22) & 7)) {
            v = (D55080 >> 22) & 7;
        } else {
            v = CALL_CDECL(0x56a030, PLAYER);
        }
        if ((int32_t)v < 0) {
            CALL_CDECL(0x486d20);
            goto L_ret1;
        }
        if (param_2 != 0) {
            CALL_CDECL(0x5adbf0, PLAYER, (uint32_t)B80C, v, flags, param_1);
            goto L_ret1;
        }
        CALL_CDECL(0x5ad740, PLAYER, (uint32_t)B80C, v, flags, param_1);
        if (param_3) CALL_CDECL(0x579930, PLAYER, 0x11, 1);
        goto L_ret1;
    }

    case 0x14:
        a = CALL_CDECL(0x402290, (uint32_t)W802);
        CALL_CDECL(0x5bdf40, buf100, 0xd1, a);
        b = CALL_CDECL(0x402460, 0x115);
        c = CALL_CDECL(0x402290, b);
        CALL_CDECL(0x5bdf40, buf200, buf100, c);
        CALL_CDECL(0x5bf800, buf200);
        goto L_adv0;

    case 0x15:
        if (D54E54 & 0x102) {
            CALL_CDECL(0x44ef40, 2);
            goto L_clr0;
        }
        if (!CALL_CDECL(0x5aa440, 0xf000f0)) return 0;
        for (i = 0; i < 24; i++) sb[i] = 0;
        FIELD(uint16_t, sb, 0) = W802;
        FIELD(uint16_t, sb, 2) = (uint16_t)(B80B & 1);
        r = CALL_CDECL(0x579a00, sb,
                       ((uint32_t)GAME_VAR(uint8_t, 0xa5504c) << 8) | (uint32_t)GAME_VAR(uint8_t, 0xa55044));
        goto L_59ebe9;

    case 0x1e:
        a = CALL_CDECL(0x402460, (uint32_t)B80A + 0x172);
        b = CALL_CDECL(0x402290, a);
        CALL_CDECL(0x5bdf40, buf200, 0xd2, b);
        CALL_CDECL(0x5bf800, buf200);
        goto L_adv0;

    case 0x1f:
        if (D54E54 & 0x102) {
            CALL_CDECL(0x486d20);
            goto L_clr0;
        }
        if (!CALL_CDECL(0x5aa440, 0xf000f0)) return 0;
        pp = D55044;
        cc = D5504C;
        q = pp & 1;
        off = cc * 0x90 + q * 0xd44;
        w = (uint32_t)GAME_VAR(uint16_t, (0xa55d74 + off)) & 0xfff;
        p = PLAYER;
        flag = 0;
        if (!CALL_CDECL(0x56a000, p)) {
            flag = 1;
            for (i = (int32_t)B80A + 1; i < 3; i++) {
                w2 = CALL_CDECL(0x402460, (uint32_t)(i + 0x172)) & 0xffff;
                for (k = 0; k < 5; k++) {
                    if ((GAME_VAR(uint32_t, (0xa55d74 + p * 0xd44 + k * 0x90)) & 0xfff) == w2
                        && CALL_CDECL(0x56a140, p, p, k)
                        && CALL_CDECL(0x569e10, p, k)) {
                        flag = 0;
                        break;
                    }
                }
            }
        }
        if ((CALL_CDECL(0x4022e0, w) & 0xffff) != (uint32_t)B80A + 0x172) return 0;
        if (!CALL_CDECL(0x56a140, p, pp, cc)) return 0;
        if (flag) {
            if (pp != p) return 0;
            if (!CALL_CDECL(0x569e10, pp, cc)) return 0;
        } else if (pp != p && !(GAME_VAR(uint8_t, (0xa55d7a + off)) & 2)) {
            return 0;
        }
        if (!CALL_CDECL(0x5aa480)) return 0;
        CALL_CDECL(0x486ca0, pp, cc);
        a = B80A;
        if (a == 0) {
            D55080 = ((((q << 12) | (cc & 7)) | 0x200) << 16) | (D55080 & 0xeff8ffff);
        } else if (a == 1) {
            D55080 = ((((q << 10) | (cc & 7)) | 0x80) << 19) | (D55080 & 0xdfc7ffff);
        } else if (a == 2) {
            D55080 = ((((q << 8) | (cc & 7)) | 0x20) << 22) | (D55080 & 0xbe3fffff);
        }
        B80A = (uint8_t)(a + 1);
        if (B80A < 3) {
            St_Back_59df40();
            return 0;
        }
        goto L_setF;

    case 0x28:
        if (!Side_Bit_59df40()) {
            w = GAME_VAR(uint16_t, (0x5dcff8 + (uint32_t)B80A * 4));
            b = CALL_CDECL(0x402460, w);
            c = CALL_CDECL(0x402290, b & 0xffff);
            CALL_CDECL(0x5bdf40, buf200, 0xd3, c);
            CALL_CDECL(0x5bf800, buf200);
        }
        goto L_adv0;

    case 0x29:
        w = CALL_CDECL(0x402460, (uint32_t)GAME_VAR(uint16_t, (0x5dd004 + (uint32_t)B80A * 4))) & 0xffff;
        p = PLAYER;
        flag = 0;
        if (!CALL_CDECL(0x56a000, p)) {
            flag = 1;
            for (i = (int32_t)B80A + 1; i < 3; i++) {
                w2 = CALL_CDECL(0x402460, (uint32_t)GAME_VAR(uint16_t, (0x5dd004 + (uint32_t)i * 4))) & 0xffff;
                for (k = 0; k < 5; k++) {
                    if ((GAME_VAR(uint32_t, (0xa55d74 + p * 0xd44 + k * 0x90)) & 0xfff) == w2
                        && CALL_CDECL(0x56a140, p, p, k)
                        && CALL_CDECL(0x569e10, p, k)) {
                        flag = 0;
                        break;
                    }
                }
            }
        }
        if (Side_Bit_59df40()) {
            side = p;
            base = 0;
            if (!flag) {
                cnt = GAME_VAR(uint8_t, (0xa55d68 + p * 0xd44));
                for (idx = 0; (int32_t)idx < (int32_t)cnt; idx++) {
                    if ((GAME_VAR(uint32_t, (0xa56434 + p * 0xd44 + idx * 4)) & 0xfff) == w)
                        goto L_59f2f2;
                }
            }
            for (j = 0; j < 2; j++) {
                side = (uint32_t)(j == 0) ^ p;
                for (idx = 0; idx < 5; idx++) {
                    uint32_t addr = 0xa55d7a + (side & 1) * 0xd44 + idx * 0x90;
                    if ((GAME_VAR(uint32_t, (addr - 6)) & 0xfff) == w
                        && CALL_CDECL(0x56a140, p, side, idx)) {
                        if (side == p || (GAME_VAR(uint8_t, addr) & 2))
                            goto L_59f2e9;
                    }
                }
            }
            return 0;
        }
        if (D54E54 & 0x102) {
            St_Back_59df40();
            return 0;
        }
        if (!CALL_CDECL(0x5aa440, 0xf100f1)) return 0;
        cc = D5504C;
        ee = D55048;
        pp = D55044;
        r = CALL_CDECL(0x570230, pp, ee, cc);
        if ((r & 0xffff) != w) return 0;
        if (flag || pp != p || ee != 0xb) {
            if ((int32_t)ee > 4) return 0;
            k = cc + ee;
            if (!CALL_CDECL(0x56a140, p, pp, k)) return 0;
            if (flag) {
                if (pp != p) return 0;
                if (!CALL_CDECL(0x569e10, pp, k)) return 0;
            } else if (pp != p && !(GAME_VAR(uint8_t, (0xa55d7a + k * 0x90 + (pp & 1) * 0xd44)) & 2)) {
                return 0;
            }
        }
        if (!CALL_CDECL(0x5aa480)) return 0;
        side = pp;
        idx = ee;
        base = cc;
        goto L_59f2e9;

    case 0x2a:
        if (!CALL_CDECL(0x56a000, PLAYER)) goto L_ret1;
        /* fallthrough */
    case 0x35:
        r = CALL_CDECL(0x56a030, PLAYER, 0, param_1);
        CALL_CDECL(0x5adbf0, PLAYER, (uint32_t)B80C, r, 0, param_1);
        goto L_ret1;

    case 0x32:
        n = CALL_CDECL(0x59def0, (uint32_t)W802);
        id = CALL_CDECL(0x4022e0, (uint32_t)W802) & 0xffff;
        msg = 0;
        switch (id) {
        case 0x5ea: msg = 0x1f7; break;
        case 0x5eb: msg = 0x213; break;
        case 0x5ec: msg = 0x216; break;
        case 0x5ed: msg = 0x215; break;
        case 0x5ee: msg = 0x217; break;
        case 0x5ef: msg = 0x218; break;
        default: break;
        }
        B80A = (uint8_t)n;
        if (CALL_CDECL(0x5709d0, PLAYER, 0x60f)) {
            if ((int32_t)n >= 2) {
                CALL_CDECL(0x5bdf40, buf100, 0xd6, msg);
                CALL_CDECL(0x5bdfc0, buf200, buf100, n);
            } else {
                CALL_CDECL(0x5bdf40, buf200, 0xd8, msg);
            }
            St_Set_59df40(0x37);
        } else {
            if ((int32_t)n >= 2) {
                CALL_CDECL(0x5bdf40, buf100, 0xd7, msg);
                CALL_CDECL(0x5bdfc0, buf200, buf100, n);
            } else {
                CALL_CDECL(0x5bdf40, buf200, 0xd9, msg);
            }
            St_Adv_59df40();
        }
        if (!Side_Bit_59df40()) CALL_CDECL(0x5bf800, buf200);
        return 0;

    case 0x33:
        if (!Side_Bit_59df40()) {
            uint32_t sv = W80A;
            a = CALL_CDECL(0x4022e0, (uint32_t)W802);
            CALL_CDECL(0x40c940, (sv >> 8) & 1, (sv & 0xff) + 6, a & 0xffff, 0);
        }
        B80A = 0;
        St_Adv_59df40();
        return 0;

    case 0x34:
        n = CALL_CDECL(0x59def0, (uint32_t)W802);
        B80A = (uint8_t)(B80A + 1);
        k = B80A;
        if ((int32_t)k > (int32_t)n) goto L_adv0;
        if (!Side_Bit_59df40()) {
            CALL_CDECL(0x40ccb0, k);
        } else {
            if ((int32_t)CALL_CDECL(0x5af5a0, PLAYER, (uint32_t)W802, 0) < 0) goto L_clr0;
        }
        r = CALL_CDECL(0x40cab0, 0);
        CALL_CDECL(0x575fe0, PLAYER, r, 0);
        return 0;

    case 0x37:
        if (!Side_Bit_59df40()) {
            D55044 = PLAYER;
            D5504C = CALL_CDECL(0x5bddb0, 5);
        } else if (!CALL_CDECL(0x5aa440, 0xf0)) {
            return 0;
        }
        id = CALL_CDECL(0x4022e0, (uint32_t)W802);
        if ((uint16_t)id == 0x5ea) {
            r = CALL_CDECL(0x56f6d0, D55044, D5504C);
            a = ((uint16_t)r == 3);
        } else {
            r = CALL_CDECL(0x56f9e0, D55044, D5504C);
            b = CALL_CDECL(0x402650, (uint32_t)W802);
            a = ((uint16_t)r == (uint16_t)b);
        }
        if (!a) return 0;
        if (!Side_Bit_59df40()) {
            if (!CALL_CDECL(0x5aa480)) return 0;
        }
        CALL_CDECL(0x5778f0, D55044, D5504C, 0);
        B80A = (uint8_t)(B80A - 1);
        if (B80A != 0) return 0;
        St_Set_59df40(0x35);
        return 0;

    case 0x50:
        a = CALL_CDECL(0x402460, 0x582);
        b = CALL_CDECL(0x402290, a);
        CALL_CDECL(0x5bdf40, buf100, 0xda, b);
        c = CALL_CDECL(0x402460, 0x584);
        a = CALL_CDECL(0x402290, c);
        CALL_CDECL(0x5bdf40, buf200, buf100, a);
        CALL_CDECL(0x5bf800, buf200);
        goto L_adv0;

    case 0x51:
        if (D54E54 & 0x102) {
            St_Set_59df40(0x50);
            CALL_CDECL(0x486d20);
            return 0;
        }
        if (!CALL_CDECL(0x5aa440, 0xf000f0)) return 0;
        pp = D55044;
        k = D55048 + D5504C;
        if (!CALL_CDECL(0x56a140, PLAYER, pp, k)) return 0;
        w = (uint32_t)GAME_VAR(uint16_t, (0xa55d74 + k * 0x90 + (pp & 1) * 0xd44)) & 0xfff;
        if ((uint16_t)CALL_CDECL(0x4022e0, w) != 0x582) {
            if ((uint16_t)CALL_CDECL(0x4022e0, w) != 0x584) return 0;
        }
        if (!CALL_CDECL(0x5aa480)) return 0;
        CALL_CDECL(0x44ef40, 1);
        CALL_CDECL(0x486ca0, pp, k);
        Set80_A_59df40();
        goto L_adv0;

    case 0x52:
        CALL_CDECL(0x5bf800, GAME_VAR(uint32_t, 0x5efa3c));
        goto L_adv0;

    case 0x53:
        if (D54E54 & 0x102) {
            St_Set_59df40(0x50);
            CALL_CDECL(0x486d20);
            return 0;
        }
        if (!CALL_CDECL(0x5aa440, 0xf000f0)) return 0;
        e = D55080;
        pp = D55044;
        k = D55048 + D5504C;
        if (pp == ((e >> 28) & 1) && k == ((e >> 16) & 7)) return 0;
        if (!CALL_CDECL(0x56a140, PLAYER, pp, k)) return 0;
        if (!CALL_CDECL(0x5aa480)) return 0;
        CALL_CDECL(0x44ef40, 1);
        CALL_CDECL(0x486ca0, pp, k);
        Set80_B_59df40();
        goto L_setF;

    case 0x5a:
        if (param_1 == 0
            || GAME_VAR(uint8_t, (0xa55d68 + PLAYER * 0xd44)) != 1
            || !CALL_CDECL(0x56a000, PLAYER)) {
            W558B4 = 0;
        } else {
            r = CALL_CDECL(0x56a200, PLAYER, 0xffffffff);
            if ((int32_t)r < 2) {
                W558B4 = 1;
            } else {
                a = CALL_CDECL(0x402290, (uint32_t)W802);
                CALL_CDECL(0x5bdf40, buf200, 0x72, a);
                CALL_CDECL(0x5bf800, buf200);
                CALL_CDECL(0x5bf9a0, 1, 0);
            }
        }
        goto L_adv0;

    case 0x5b:
        if (W558B4 == 0) {
            St_Set_59df40(1);
            return 0;
        }
        r = CALL_CDECL(0x56a030, PLAYER, 0, 1);
        CALL_CDECL(0x5ad740, PLAYER, (uint32_t)B80C, r, 0, 1);
        if (param_3) CALL_CDECL(0x579930, PLAYER, 0x11, 1);
        goto L_ret1;

    default:
        goto L_clr0;
    }

L_59ebe9:
    if (r == 0) return 0;
L_59ebf0:
    if (!CALL_CDECL(0x5aa480)) return 0;
    CALL_CDECL(0x44ef40, 1);
    CALL_CDECL(0x486ca0, D55044, D55048 + D5504C);
    Set80_A_59df40();
    goto L_setF;

L_59f2e9:
    if (idx == 0xb) {
        idx = base;
        goto L_59f2f2;
    }
    CALL_CDECL(0x577b30, side, base + idx);
    goto L_59f342;

L_59f2f2:
    if ((int32_t)idx < (int32_t)(uint32_t)B80C) B80C = (uint8_t)(B80C - 1);
    r = CALL_CDECL(0x5700f0, side, 0xb, idx, 0);
    CALL_CDECL(0x575af0, side, r, 0);
L_59f342:
    B80A = (uint8_t)(B80A + 1);
    if (B80A >= 3) goto L_adv0;
    St_Back_59df40();
    return 0;

L_setF:
    St_Set_59df40(0xf);
    return 0;
L_adv0:
    St_Adv_59df40();
    return 0;
L_clr0:
    W804 &= 0xfffd;
    return 0;
L_ret1:
    W804 &= 0xfffd;
    return 1;
}
