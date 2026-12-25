#include "../decomp.h"

GAME_FN(0x40a3c0, CDECLCALL, uint32_t, sub_40a3c0, (void)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint32_t b3 = GAME_VAR(uint8_t, 0xa550a3);
    uint32_t ebx = GAME_VAR(uint32_t, Event_Current) & 0xffffu;
    uint32_t var_0c = b3 >> 4;
    uint32_t var_18 = (b3 >> 1) & 1u;
    uint32_t var_14 = b3 & 1u;

    *(volatile uint32_t *)(fr + 0x0c) = var_0c;
    *(volatile uint32_t *)(fr + 0x18) = var_18;
    *(volatile uint32_t *)(fr + 0x14) = var_14;

    uint32_t var_10 = ((uint32_t)GAME_VAR(uint16_t, Event_Arg3) << 16)
                    | (GAME_VAR(uint32_t, Event_Arg2) & 0xffffu);
    *(volatile uint32_t *)(fr + 0x10) = var_10;

    ebx >>= 15;

    uint32_t r = CALL(Card_FromKind, var_10 & 0xfffu);
    uint32_t old10 = *(volatile uint32_t *)(fr + 0x10);
    uint32_t new10 = (old10 & 0xfffff000u) | (r & 0xfffu);
    *(volatile uint32_t *)(fr + 0x10) = new10;
    uint32_t edi = new10 & 0xfffu;

    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t sel = state & 0x7fu;

    if (sel > 3) return sel;

    switch (sel) {
    case 0: {
        uint32_t a0c = *(volatile uint32_t *)(fr + 0x0c);
        uint32_t a18 = *(volatile uint32_t *)(fr + 0x18);
        uint32_t a14 = *(volatile uint32_t *)(fr + 0x14);
        CALL(Place_PutMonster, ebx, a0c, (uint32_t *)(fr + 0x10), a18, a14);

        uint32_t cur0c = *(volatile uint32_t *)(fr + 0x0c);
        uint32_t tbl_addr = Place_State + 0x90u * cur0c + 0xd44u * (ebx & 1u);
        GAME_VAR(uint32_t, tbl_addr) |= 0x20008u;

        uint32_t ptr = CALL(Card_At, ebx, cur0c, 0);
        uint32_t toff = 0xd44u * (ebx & 1u);

        uint32_t old = GAME_VAR(uint32_t, ptr);
        uint32_t tb = GAME_VAR(uint8_t, 0xa55d66u + toff);
        uint32_t al = (uint32_t)*(volatile uint8_t *)(fr + 0x14);

        uint32_t edxval = (old & 0x80ffffffu) | ((tb & 0x7fu) << 24);
        GAME_VAR(uint32_t, ptr) = edxval;
        GAME_VAR(uint16_t, 0xa55d66u + toff) =
            (uint16_t)(GAME_VAR(uint16_t, 0xa55d66u + toff) + 1u);

        uint32_t cl = (uint32_t)*(volatile uint8_t *)(fr + 0x18);
        uint32_t packed_al = ((al << 1) | (cl & 1u)) & 0xffu;
        uint32_t cx = (packed_al << 8) | (uint32_t)*(volatile uint8_t *)(fr + 0x0c);
        cx = (cx << 6) | (ebx & 1u);
        *(volatile uint16_t *)(fr + 0x18) = (uint16_t)cx;

        uint32_t obj = CALL(new_54a1d0, 0x188);
        uint32_t res;
        if (obj == 0) {
            res = 0;
        } else {
            res = CALL(EffectSummonCtor_44fcc0, (void *)obj, edi,
                            (uint32_t *)(fr + 0x18));
        }

        uint32_t g = GAME_VAR(uint32_t, 0x5f3280);

        volatile uint32_t *sr = (volatile uint32_t *)(fr + 0x1c);
        sr[1] = 0;
        sr[0] = 0x5da438u;
        sr[3] = 0;
        sr[2] = 0;

        CALL(SharedRef_Set, (void *)(fr + 0x1c), res);

        uint32_t endv = GAME_VAR(uint32_t, g + 0x1330u);
        CALL(Vec16_Insert_40c3e0, (void *)(g + 0x1328u), endv,
                  (uint32_t *)(fr + 0x1c));

        CALL(SharedRef_Dtor_40c240, (void *)(fr + 0x1c));

        uint32_t g2 = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t vtbl = GAME_VAR(uint32_t, g2 + 0x3cu);
        uint32_t fn = GAME_VAR(uint32_t, vtbl + 0x24u);
        CALL_THIS(fn, (void *)(g2 + 0x3cu), edi);

        uint32_t s = GAME_VAR(uint32_t, Command_State) & 0xffffc07fu;
        s = s ^ (((s + 1u) ^ s) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = s;
        return s;
    }
    case 1: {
        uint32_t eax = state;
        uint32_t edx = (eax & 0xffffff80u) + 0x80u;
        edx ^= eax;
        edx &= 0x3f80u;
        eax ^= edx;
        GAME_VAR(uint32_t, Command_State) = eax;
        if ((eax & 0x3f80u) >= 0x400u) {
            uint32_t ecx = eax & 0xffffc07fu;
            ecx = ecx ^ (((ecx + 1u) ^ ecx) & 0x7fu);
            GAME_VAR(uint32_t, Command_State) = ecx;
        }
        return eax & 0x3f80u;
    }
    case 2: {
        uint32_t al = (((var_14 & 0xffu) << 1) | ((var_18 & 0xffu) & 1u)) & 0xffu;
        uint32_t cx = (al << 8) | (var_0c & 0xffu);
        cx = (cx << 6) | (ebx & 1u);
        *(volatile uint16_t *)(fr + 0x0c) = (uint16_t)cx;

        CALL(sub_40ce70, edi, (uint32_t *)(fr + 0x0c));

        uint32_t eax = GAME_VAR(uint32_t, Command_State);
        eax = eax ^ (((eax + 1u) ^ eax) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = eax;
        return eax;
    }
    default: { /* case 3 */
        uint32_t g = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t p = GAME_VAR(uint32_t, g + 0x132cu);
        uint32_t end = GAME_VAR(uint32_t, g + 0x1330u);
        if (p == end) {
            uint32_t ecx = state & 0xffffbfffu;
            GAME_VAR(uint32_t, Command_State) = ecx;
            return end;
        }
        for (;;) {
            uint32_t objp = GAME_VAR(uint32_t, p + 4u);
            uint32_t vtbl = GAME_VAR(uint32_t, objp);
            uint32_t fn = GAME_VAR(uint32_t, vtbl + 4u);
            uint32_t res = CALL_THIS(fn, (void *)objp);
            if ((res & 0xffu) != 0) return res;
            end = GAME_VAR(uint32_t, g + 0x1330u);
            p += 0x10u;
            if (p == end) break;
        }
        uint32_t ecx = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = ecx;
        return end;
    }
    }
}
