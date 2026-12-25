#include "../decomp.h"

/* 1 if the trunk holds a card that a pack up to the current one offers, but the current one does not */
GAME_FN(0x5bedd0, CDECLCALL, uint32_t, Trunk_HasOlderCards, (void)) {
    uint32_t card = 1;
    uint32_t slot = ADDR(Trunk_CardFlags);
    do {
        if (GAME_VAR(uint8_t, slot) != 0) {
            uint32_t entry = CALL(CardPack_GetEntry, card);
            uint32_t up_to = CALL(CardPack_GetMaskUpTo);
            if ((entry & up_to & 0xffff) != 0) {
                entry = CALL(CardPack_GetEntry, card);
                uint32_t current = CALL(CardPack_GetMask);
                if ((entry & current & 0xffff) == 0)
                    return 1;
            }
        }
        slot += 2;
        card++;
    } while ((int32_t)slot < ADDR(Trunk_CardFlagsEnd));
    return 0;
}
