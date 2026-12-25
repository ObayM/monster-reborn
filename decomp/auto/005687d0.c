#include "../decomp.h"

static uint32_t Key_5687d0(uint32_t v) {
    return ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2;
}

/* finds the location code of the card entry whose key (bit12 + bits24..30*2) equals param */
GAME_FN(0x5687d0, CDECLCALL, uint32_t, Card_FindLocation, (int32_t key)) {
    uint32_t i, j;
    uint32_t k = (uint32_t)key;

    for (i = 0; i < 2; i++) {
        uint32_t *p = (uint32_t *)(ADDR(Place_Card) + (i & 1) * 0xd44);
        for (j = 0; j <= 10; j++, p += 0x24) {
            uint32_t v = *p;
            if ((v & 0xfff) != 0 && Key_5687d0(v) == k)
                return ((j & 0xff) << 8) | (i & 0xff);
        }
    }

    for (i = 0; i < 2; i++) {
        uint32_t base = (i & 1) * 0xd44;
        uint16_t w = *(uint16_t *)(ADDR(Player_GraveCount) + base);
        int32_t n;
        int32_t c;
        uint32_t *p;

        n = w & 0xff;
        p = (uint32_t *)(ADDR(Player_Grave) + base);
        for (c = 0; c < n; c++, p++)
            if (Key_5687d0(*p) == k)
                return ((uint32_t)(c & 0xffff) << 16) | (i & 0xff) | 0xe00;

        n = *(uint8_t *)(ADDR(Player_BanishedCount) + base);
        p = (uint32_t *)(ADDR(Player_Banished) + base);
        for (c = 0; c < n; c++, p++)
            if (Key_5687d0(*p) == k)
                return ((uint32_t)(c & 0xffff) << 16) | (i & 0xff) | 0xf00;

        n = (*(uint16_t *)(ADDR(Player_HandCount) + base)) >> 8;
        p = (uint32_t *)(ADDR(Player_Deck) + base);
        for (c = 0; c < n; c++, p++)
            if (Key_5687d0(*p) == k)
                return ((uint32_t)(c & 0xffff) << 16) | (i & 0xff) | 0xd00;

        n = w >> 8;
        p = (uint32_t *)(ADDR(Player_Fusion) + base);
        for (c = 0; c < n; c++, p++)
            if (Key_5687d0(*p) == k)
                return ((uint32_t)(c & 0xffff) << 16) | (i & 0xff) | 0xc00;
    }

    for (i = 0; i < 2; i++) {
        uint32_t base = (i & 1) * 0xd44;
        int32_t n = *(uint8_t *)(ADDR(Player_HandCount) + base);
        int32_t c;
        uint32_t *p = (uint32_t *)(ADDR(Player_Hand) + base);
        for (c = 0; c < n; c++, p++)
            if (Key_5687d0(*p) == k)
                return ((uint32_t)(c & 0xffff) << 16) | (i & 0xff) | 0xb00;
    }

    {
        uint32_t *p = (uint32_t *)ADDR(Battle_AttackerCard);
        uint32_t idx = 0;
        while ((int32_t)(uintptr_t)p < 0xa57984) {
            if (Key_5687d0(*p) == k) {
                uint32_t s = Battle_State & 0xffff;
                uint32_t lo, hi;
                if (idx == 0) {
                    lo = s & 1;
                    hi = s >> 8;
                } else {
                    lo = (s >> 1) & 1;
                    hi = s >> 11;
                }
                hi &= 7;
                return 0xffff0000 | (hi << 8) | lo;
            }
            p += 0x24;
            idx++;
        }
    }
    return 0x1000;
}
