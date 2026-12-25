#include "../types/duel.h"

/* the effect the card's own checks are run on: who uses it, from where, and its serial number */
static void init_response(Effect *effect, uint32_t id, uint32_t from, uint32_t card_word)
{
    effect->id = id;
    effect->from = from;
    effect->flags = Card_Serial(card_word) << 5 & 0x1fe0;
    for (uint32_t i = 0; i < 5; i++) effect->targets[i] = 0;
    effect->value = 0;
}

/* notes in the menu that the computer uses the card at this place */
static void pick_response(uint32_t place, uint32_t spot, uint32_t player, uint32_t id)
{
    Menu_Cursor &= 0xff;
    Menu_Card = (uint16_t)id;

    uint32_t serial = Card_Serial(GAME_VAR(uint32_t, spot));
    uint8_t old_serial = GAME_VAR(uint8_t, ADDR(Menu_Serial));
    Menu_Serial ^= (uint16_t)((serial ^ old_serial) & 0xff);

    int32_t at = (int32_t)place;
    uint32_t row = (uint32_t)(at / 5);
    uint8_t old_place = GAME_VAR(uint8_t, ADDR(Menu_Place));
    Menu_Place = (uint16_t)((((player & 1) << 8) | old_place) ^ (row * 5) << 9);

    uint32_t column = (uint32_t)(at % 5);
    uint8_t old_index = GAME_VAR(uint8_t, ADDR(Menu_Index));
    Menu_Index ^= (uint16_t)(((column & 0xff) ^ old_index) & 0xff);

    uint32_t state = GAME_VAR(uint32_t, ADDR(Menu_State));
    Menu_State = (uint16_t)((state & 0xff9f) | 0x1a);
}

GAME_FN(0x5b3620, CDECLCALL, uint32_t, Cpu_TryResponse,
        (uint32_t player, uint32_t card, uint32_t cause)) {
    uint32_t id = CALL(Card_FromKind, GAME_VAR(uint16_t, card)) & 0xffff;

    if (CALL(Card_IsNegated, player, PLACE_SPELL, id) != 0) {
        return 0;
    }

    uint32_t count = GAME_VAR(uint32_t, ADDR(Chain_Count)) & 0xffff;
    for (int32_t i = 0; i < (int32_t)count; i++) {
        if ((*(uint8_t *)&CHAIN[i].from & 1) == player) {
            if (CHAIN[i].id == (uint16_t)id) return 0;
        }
    }

    if (CALL(Card_IsMonster, id) != 0) {
        uint32_t pbit = player & 1u;
        uint32_t poff = pbit * 0xd44u;
        uint32_t ptr = ADDR(Place_Card) + poff;
        int32_t idx;

        for (idx = 0; idx <= 4; ++idx, ptr += 0x90u) {
            uint32_t entry = ((Place *)ptr)->card.word;
            Effect act;

            if ((entry & 0xfff) != id) continue;
            if (!((uint8_t)((Place *)ptr)->flags & 2)) continue;

            init_response(&act, id, pbit | (((uint32_t)idx & 0x1fu) << 1), entry);

            if (CALL(Effect_CanUseFaceUp, &act, cause) == 0) continue;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), &act, cause) == 0) continue;

            pick_response((uint32_t)idx, ptr, player, id);
            return 1;
        }
        return 0;
    } else {
        uint32_t pbit = player & 1u;
        uint32_t poff = pbit * 0xd44u;
        uint32_t ptr = ADDR(SpellPlace_Card) + poff;
        int32_t idx;

        for (idx = 5; idx <= 10; ++idx, ptr += 0x90u) {
            uint32_t entry = GAME_VAR(uint32_t, ptr);
            Effect act;
            uint32_t usable;

            if ((entry & 0xfffu) != id) continue;

            init_response(&act, id, pbit | (((uint32_t)idx & 0x1fu) << 1), entry);

            if ((GAME_VAR(uint8_t, ptr + 6) & 2u) != 0) {
                usable = CALL(Effect_CanUseFaceUp, &act, cause);
            } else {
                usable = CALL(Effect_CanUseSet, &act, cause);
            }
            if (usable == 0) continue;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), &act, cause) == 0) continue;

            pick_response((uint32_t)idx, ptr, player, id);
            return 1;
        }

        {
            uint32_t raw = GAME_VAR(uint16_t, card);
            int32_t found = (int32_t)CALL(Hand_FindKind, player, raw);
            uint32_t at;
            uint32_t in_hand;
            uint32_t entry;
            Effect act;

            if (found < 0) return 0;

            at = (uint32_t)found + pbit * 0x351u;
            in_hand = ADDR(Player_Hand) + at * 4u;
            entry = GAME_VAR(uint32_t, in_hand);

            init_response(&act, id, pbit | PLACE_HAND << 1, entry);

            if (CALL(Effect_CanUseSet, &act, cause) == 0) return 0;
            if (CALL_CDECL(GAME_VAR(uint32_t, card + 4), &act, cause) == 0) return 0;

            Menu_Cursor &= 0xff;
            Menu_Card = (uint16_t)id;

            {
                uint32_t again = GAME_VAR(uint32_t, in_hand);
                uint32_t val = Card_Serial(again);
                uint8_t old0e = GAME_VAR(uint8_t, ADDR(Menu_Serial));
                uint16_t dx0e = (uint16_t)((val ^ (uint32_t)old0e) & 0xffu);
                uint8_t old0c = GAME_VAR(uint8_t, ADDR(Menu_Index));
                uint8_t old0a = GAME_VAR(uint8_t, ADDR(Menu_Place));
                uint32_t v4 = GAME_VAR(uint32_t, ADDR(Menu_State));
                uint16_t ax0a = (uint16_t)(
                    (((uint32_t)((player & 1u) | 0x16u)) << 8) | (uint32_t)old0a
                );
                uint16_t dx0c = (uint16_t)(
                    ((((uint32_t)found) & 0xffu) ^ (uint32_t)old0c) & 0xffu
                );

                Menu_Place = ax0a;
                Menu_Serial =
                    (uint16_t)(Menu_Serial ^ dx0e);
                Menu_Index =
                    (uint16_t)(Menu_Index ^ dx0c);

                v4 = (v4 & 0xff9fu) | 0x1au;
                Menu_State = (uint16_t)v4;
            }

            return 1;
        }
    }
}
