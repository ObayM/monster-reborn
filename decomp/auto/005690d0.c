#include "../decomp.h"

GAME_FN(0x5690d0, CDECLCALL, uint32_t, Deck_RemoveCard, (uint32_t param_1, uint32_t *param_2)) {
    uint32_t sel;
    uint32_t esi;
    uint16_t *hdr;
    uint32_t *entries;
    int32_t index;

    sel = param_1 & 1;
    esi = sel * 3396u;
    hdr = (uint16_t *)(ADDR(Player_HandCount) + esi);
    entries = (uint32_t *)(ADDR(Player_Deck) + esi);

    if ((*hdr & 0xff00) == 0)
        return 0;

    index = 0;
    for (;;) {
        uint32_t v;
        int eq;

        v = CALL(Duel_GetVersion);
        if ((int32_t)v <= 0x3e8) {
            eq = (((entries[index] ^ *param_2) & 0xfff) == 0);
        } else {
            eq = (entries[index] == *param_2);
        }

        if (eq) {
            uint16_t W;
            uint32_t ecx, eax, newhi;

            W = *hdr;
            ecx = (uint32_t)W & 0xff00u;
            eax = (~(uint32_t)W) & 0xffu;
            ecx = ecx - 1u;
            eax ^= ecx;
            *hdr = (uint16_t)eax;
            newhi = (eax & 0xffffu) >> 8;

            if (index < (int32_t)newhi) {
                int32_t counter;
                uint32_t *p;

                counter = index;
                p = entries + index;
                while (counter < (int32_t)newhi) {
                    CALL(Card_Copy, (uint32_t)p, (uint32_t)(p + 1));
                    counter++;
                    p++;
                    newhi = ((uint32_t)(*hdr) & 0xffffu) >> 8;
                }
            }
            return 1;
        }

        index++;
        if (!(index < (int32_t)((uint32_t)(*hdr) >> 8)))
            return 0;
    }
}
