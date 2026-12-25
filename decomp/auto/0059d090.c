#include "../decomp.h"

GAME_FN(0x59d090, CDECLCALL, uint32_t, Field_RunOrichalcosShunoros, (void)) {
    uint32_t n;
    for (n = 0; n < 2; n++) {
        uint32_t player = (Duel_Phase & 1) ^ n;
        uint32_t base = ADDR(Place_Card) + (player & 1) * 0xd44;
        int32_t slot;
        for (slot = 0; slot < 5; slot++) {
            uint32_t card_word = GAME_VAR(uint32_t, base + slot * 0x90);
            uint32_t card_id = card_word & 0xfff;
            if ((uint16_t)CALL(Card_Kind, card_id) == 0x464 &&
                (GAME_VAR(uint8_t, base + slot * 0x90 + 6) & 2) != 0 &&
                CALL(Card_IsProhibited, card_id,
                     ((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2) == 0) {
                uint32_t mask = 0;
                uint32_t c;
                int32_t shift = 0;
                for (c = 0; shift < 0x20; c++, shift += 0x10) {
                    uint32_t b2 = ADDR(Place_Flags) + (c & 1) * 0xd44;
                    int32_t iv;
                    for (iv = 0; iv < 5; iv++, b2 += 0x90) {
                        if ((GAME_VAR(uint32_t, b2 - 6) & 0xfff) != 0 &&
                            (GAME_VAR(uint8_t, b2) & 2) != 0 &&
                            CALL(Place_CountAttached, c, iv, 0x464) == 0) {
                            if (CALL(Field_CountSameName, c, iv) != 0) {
                                mask |= 1u << ((shift + iv) & 31);
                            } else {
                                uint32_t from = (((uint32_t)slot & 0xff) << 8) | (player & 0xff);
                                uint32_t to = (((uint32_t)iv & 0xff) << 8) | (c & 0xff);
                                CALL(Event_AddLink, player, from, to, 8);
                            }
                        }
                    }
                }
                if (mask == 0) return 0;
                uint32_t active = CALL(Field_CountActive, Duel_Phase & 1, 0x464);
                uint32_t turn_player = Duel_Phase & 1;
                uint32_t card;
                CALL(Event_Post, 0x1e, 0x464, 1, 0);
                card = CALL(Card_FromKind, 0x464) & 0xffff;
                CALL(Field_Destroy, (uint32_t)(active == 0) ^ turn_player, card, mask);
                return 1;
            }
        }
    }
    return 0;
}
