#include "../decomp.h"

/* Deck-edit screen init: builds the wallpaper path, sets up the buttons, and checks for a saved deck.ydc */
GAME_FN(0x46e260, THISCALL, uint32_t, DeckEdit_Init_46e260, (uint8_t *self)) {
    uint32_t o1[4], o2[4], tmp[4], bt[4], st[4];
    uint8_t dm[2];
    uint32_t s1, s2, r, vt, len, i;
    uint8_t *src, *dst;

    GAME_VAR(uint32_t, 0x5f3384) = (uint32_t)self;
    CALL_THIS(0x5664f0, *(uint32_t *)(self + 0xc) + 0x410);
    {
        uint32_t obj = *(uint32_t *)(self + 0xc) + 0x248;
        uint32_t v = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(v + 0x18), obj);
    }

    s1 = CALL_THIS(0x40e960, (uint32_t)o1, (uint32_t)0x5ec3d8, (uint32_t)&dm[0]);
    s2 = CALL_THIS(0x40e960, (uint32_t)o2, (uint32_t)0x5eb5e0, (uint32_t)&dm[1]);
    CALL_CDECL(0x40eed0, (uint32_t)tmp, s2, s1);
    vt = *(uint32_t *)(self + 0x10);
    CALL_THIS(*(uint32_t *)vt, (uint32_t)(self + 0x10), tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL_THIS(0x402850, (uint32_t)o2, 1);
    CALL_THIS(0x402850, (uint32_t)o1, 1);

    CALL_THIS(0x46f1d0, (uint32_t)(self + 0xa0), 0);

    r = CALL_CDECL(0x41c370);
    bt[0] = 0x5db008; bt[1] = r; bt[2] = 0; bt[3] = 0;
    CALL_THIS(0x462430, (uint32_t)(self + 0x5f78), (uint32_t)0x5ec44c, bt[0], bt[1], bt[2], bt[3]);

    r = CALL_CDECL(0x41c370);
    bt[0] = 0x5db008; bt[1] = r; bt[2] = 0; bt[3] = 0;
    CALL_THIS(0x462430, (uint32_t)(self + 0x6040), (uint32_t)0x5ec438, bt[0], bt[1], bt[2], bt[3]);

    r = CALL_CDECL(0x41c370);
    bt[0] = 0x5db008; bt[1] = r; bt[2] = 0; bt[3] = 0;
    CALL_THIS(0x462430, (uint32_t)(self + 0x6108), (uint32_t)0x5ec424, bt[0], bt[1], bt[2], bt[3]);

    vt = *(uint32_t *)(self + 0x5254);
    *(uint32_t *)(self + 0x535c) = 0;
    *(uint32_t *)(self + 0x52d4) = 0xffffd8f1;
    *(uint8_t *)(self + 0x52d8) = 0;
    CALL_THIS(*(uint32_t *)(vt + 0x68), (uint32_t)(self + 0x5254), 0x1cd, 0x258, 0);

    if (CALL_CDECL(0x4834c0) == 0) {
        CALL_CDECL(0x4834a0);
        ((uint8_t *)st)[0] = dm[1];
        CALL_THIS(0x402850, (uint32_t)st, 0);
        src = (uint8_t *)0x5eb6dc;
        len = 0;
        while (src[len] != 0) len++;
        if ((uint8_t)CALL_THIS(0x402980, (uint32_t)st, len, 1) != 0) {
            dst = (uint8_t *)st[1];
            for (i = 0; i < len; i++) dst[i] = src[i];
            CALL_THIS(0x402960, (uint32_t)st, len);
        }
        r = CALL_CDECL(0x447870);
        r = CALL_THIS(0x44aa00, r, st[0], st[1], st[2], st[3]);
        *(uint8_t *)(self + 0x5360) = ((int32_t)r > 0);
    } else {
        *(uint8_t *)(self + 0x5360) = 0;
    }

    CALL_THIS(0x463d60, (uint32_t)(self + 0x536c), 0, 1);
    *(uint32_t *)(self + 0x6b4) = (uint32_t)(self + 0x536c);
    *(uint8_t *)(GAME_VAR(uint32_t, 0x5f2fb8) + 0x389) = 0;
    return CALL_CDECL(0x5c03d0, 0x20000003, 0xf);
}
