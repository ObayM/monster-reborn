#include "../decomp.h"

GAME_FN(0x5bdc50, CDECLCALL, void, Deck_MakeStarter, (void)) {
    uint32_t eaxv, saved, esi, idx, addr, word, ret, r2, r3;
    int32_t count, i;

    GAME_VAR(uint16_t, Deck_MainCount) = 0;
    GAME_VAR(uint16_t, Deck_SideCount) = 0;
    GAME_VAR(uint16_t, Deck_FusionCount) = 0;

    count = GAME_VAR(int32_t, 0x5dd9b4);
    eaxv = 1;
    if (count > 0) {
        saved = (uint32_t)count + 1;
        eaxv = saved;
        addr = 0x5dd9b8;
        for (i = 0; i < count; i++) {
            word = *(uint16_t *)addr;
            addr += 4;
            eaxv = (eaxv & 0xffff0000u) | word;
            ret = CALL(Card_FromKind, eaxv);
            esi = ret & 0xffffu;
            idx = (uint32_t)GAME_VAR(uint16_t, Deck_MainCount);
            *(uint16_t *)(Deck_Main + idx * 2u) = (uint16_t)esi;
            GAME_VAR(uint16_t, Deck_MainCount) = (uint16_t)(GAME_VAR(uint16_t, Deck_MainCount) + 1);
            r2 = CALL(Deck_CountCard, 0u, esi);
            r3 = CALL(Trunk_AddUpTo, esi, r2);
            *(uint16_t *)(Trunk_Cards + esi * 2u) |= 0x4000;
            eaxv = r3;
        }
        eaxv = saved;
    }

    count = *(int32_t *)(uint32_t)(0x5dd9b4u + eaxv * 4u);
    eaxv++;
    if (count > 0) {
        addr = 0x5dd9b4u + eaxv * 4u;
        for (i = 0; i < count; i++) {
            word = *(uint16_t *)addr;
            addr += 4;
            eaxv = (eaxv & 0xffff0000u) | word;
            ret = CALL(Card_FromKind, eaxv);
            esi = ret & 0xffffu;
            idx = (uint32_t)GAME_VAR(uint16_t, Deck_FusionCount);
            *(uint16_t *)(Deck_Fusion + idx * 2u) = (uint16_t)esi;
            GAME_VAR(uint16_t, Deck_FusionCount) = (uint16_t)(GAME_VAR(uint16_t, Deck_FusionCount) + 1);
            r2 = CALL(Deck_CountCard, 0u, esi);
            r3 = CALL(Trunk_AddUpTo, esi, r2);
            *(uint16_t *)(Trunk_Cards + esi * 2u) |= 0x4000;
            eaxv = r3;
        }
    }
}
