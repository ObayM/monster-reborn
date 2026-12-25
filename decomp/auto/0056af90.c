#include "../decomp.h"

/* Scans the two board groups indexed by (a & 1, b), calls Place_RemoveLink for matching entries,
   then masks a flag word and conditionally sets a card-id-dependent bit. */
GAME_FN(0x56af90, CDECLCALL, void, sub_56af90, (uint32_t a, uint32_t b)) {
    uint32_t bit = a & 1u;
    uint32_t idx = b * 0x90u + bit * 0xd44u;
    uint32_t off, ptr;
    int32_t n, k;
    uint16_t want;
    int g, i;

    if ((*(uint32_t *)(uintptr_t)(Place_Card + idx) & 0xfffu) == 0)
        return;

    n = (int32_t)*(uint16_t *)(uintptr_t)(Place_LinkCount + idx) - 1;
    while (n >= 0) {
        uint8_t *p;
        uint32_t t;
        off = (uint32_t)n + b * 72u + bit * 1698u;
        p = (uint8_t *)(uintptr_t)(Place_LinkKind + off * 2u);
        t = (uint32_t)*p & 0xfu;
        if (t == 6u || t == 8u || t == 0xbu || t == 0xcu)
            CALL(Place_RemoveLink, a, b, (uint32_t)n);
        n--;
    }

    for (g = 0; g < 2; g++) {
        ptr = Place_LinkCount + (uint32_t)(g & 1) * 0xd44u;
        for (i = 0; i < 5; i++) {
            k = (int32_t)*(uint16_t *)(uintptr_t)ptr - 1;
            while (k >= 0) {
                uint8_t *e;
                off = (uint32_t)k + (uint32_t)i * 72u + (uint32_t)(g & 1) * 1698u;
                e = (uint8_t *)(uintptr_t)(Place_LinkFrom + off * 2u);
                if ((e[0x40] & 0xfu) == 8u) {
                    want = (uint16_t)((a & 0xffu) | ((b & 0xffu) << 8));
                    if (*(uint16_t *)(void *)e == want)
                        CALL(Place_RemoveLink, (uint32_t)g, (uint32_t)i, (uint32_t)k);
                }
                k--;
            }
            ptr += 0x90u;
        }
    }

    *(uint16_t *)(uintptr_t)(Place_Flags + idx) &= 0xfe03u;

    {
        uint32_t id = (uint32_t)*(uint16_t *)(uintptr_t)(Place_Card + idx) & 0xfffu;
        uint32_t r = CALL(Card_Kind, id) & 0xffffu;
        if (r == 0xfu || r == 0x62u || (r >= 0x172u && r <= 0x174u) ||
            r == 0x1acu || r == 0x1cdu || r == 0x243u || r == 0x2dau ||
            r == 0x2e6u || r == 0x458u || r == 0x45cu || r == 0x4e6u ||
            r == 0x536u || r == 0x540u || r == 0x5e9u)
            *(uint8_t *)(uintptr_t)(0xa55d7bu + idx) |= 2u;
    }
}
