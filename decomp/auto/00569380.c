#include "../decomp.h"

/* fills the deck and the fusion deck at the start of a duel */
GAME_FN(0x569380, CDECLCALL, void, Deck_PutAllCards, (uint32_t p)) {
    uint32_t flag = (p == ((~Duel_Seats) & 1u)) ? 1u : 0u;
    uint32_t ebx = p * 0xd44u;
    uint32_t counter = 1;
    uint32_t pm, esi, edi, i;
    uint32_t src, dst;

    CALL(MemZero, ADDR(Player_Deck) + ebx, 0x140);
    pm = p & 1u;
    esi = pm * 0xd44u;
    edi = flag * 0xe2u;
    GAME_VAR(uint16_t, ADDR(Player_HandCount) + esi) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Player_HandCount) + esi) & 0xff);

    if (GAME_VAR(uint16_t, ADDR(Deck_MainCount) + edi) != 0) {
        src = ADDR(Deck_Main) + edi;
        dst = ADDR(Player_Deck) + esi;
        i = 0;
        do {
            uint32_t v = (GAME_VAR(uint16_t, src) & 0xfffu) | (GAME_VAR(uint32_t, dst) & 0xffffe000u) | (pm << 12);
            GAME_VAR(uint32_t, dst) = v;
            if ((int32_t)CALL(Duel_GetVersion) > 1000) {
                uint32_t n = ((counter & 0x7fu) << 24) | (GAME_VAR(uint32_t, dst) & 0x80ffffffu);
                counter++;
                GAME_VAR(uint32_t, dst) = n;
            }
            src += 2;
            {
                uint32_t w = GAME_VAR(uint16_t, ADDR(Player_HandCount) + esi);
                GAME_VAR(uint16_t, ADDR(Player_HandCount) + esi) = (uint16_t)((((w & 0xff00u) + 0x100u) ^ (w & 0xffu)));
            }
            i++;
            dst += 4;
        } while ((int32_t)i < (int32_t)GAME_VAR(uint16_t, ADDR(Deck_MainCount) + edi));
    }

    GAME_VAR(uint16_t, ADDR(Player_GraveCount) + esi) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Player_GraveCount) + esi) & 0xff);

    if (GAME_VAR(uint16_t, ADDR(Deck_FusionCount) + edi) != 0) {
        src = ADDR(Deck_Fusion) + edi;
        dst = ADDR(Player_Fusion) + esi;
        i = 0;
        do {
            uint32_t v = (GAME_VAR(uint16_t, src) & 0xfffu) | (GAME_VAR(uint32_t, dst) & 0xffffe000u) | (pm << 12);
            GAME_VAR(uint32_t, dst) = v;
            if ((int32_t)CALL(Duel_GetVersion) > 1000) {
                uint32_t n = ((counter & 0x7fu) << 24) | (GAME_VAR(uint32_t, dst) & 0x80ffffffu);
                counter++;
                GAME_VAR(uint32_t, dst) = n;
            }
            src += 2;
            {
                uint32_t w = GAME_VAR(uint16_t, ADDR(Player_GraveCount) + esi);
                uint32_t nw = ((w & 0xff00u) + 0x100u) ^ (w & 0xffu);
                i++;
                dst += 4;
                GAME_VAR(uint16_t, ADDR(Player_GraveCount) + esi) = (uint16_t)nw;
            }
        } while ((int32_t)i < (int32_t)GAME_VAR(uint16_t, ADDR(Deck_FusionCount) + edi));
    }

    GAME_VAR(uint16_t, 0xa55d66u + ebx) = (uint16_t)counter;
}
