#include "../types/duel.h"

/* Flags the copy of Parasite Paracide in its owner's hand, so it can't be discarded */
GAME_FN(0x57ccc0, CDECLCALL, uint32_t, Cost_ParasiteParacide, (uint8_t *param)) {
    uint32_t flags = FIELD(uint16_t, param, 2);

    /* only the part of the effect that comes by itself */
    if ((flags & 0x3000u) == 0x2000u) {
        uint32_t player = flags & 1;
        uint32_t serial = (FIELD(uint16_t, param, 4) >> 5) & 0xff;
        int32_t found = (int32_t)CALL(Hand_FindSerial, player, serial);

        if (found >= 0) {
            uint32_t hand_index = player + (uint32_t)found + player * 0x350;
            Card *card = (Card *)(ADDR(Player_Hand) + hand_index * 4);
            uint32_t slot = CALL(Hand_IsParasite, player, card);

            if (slot != 0)
                CALL(Event_PostFlag, FIELD(uint16_t, param, 2) & 1, 0xb, slot - 1);
        }
    }
    return 1;
}
