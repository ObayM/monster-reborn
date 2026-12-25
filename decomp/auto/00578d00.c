#include "../types/events.h"

/* Sends the cards of one kind from the player's deck, and then from his fusion pile, to the
 * graveyard; unless `all`, only the first one. While Dark Magician of Chaos is active anywhere
 * on the table, Deck_BanishKind banishes them instead. */
GAME_FN(0x578d00, CDECLCALL, void, Deck_SendKindToGrave,
        (uint32_t player, uint32_t kind, uint32_t all, uint32_t how))
{
    uint32_t player_offset;
    uint32_t sent = 0;
    uint32_t index;
    uint32_t *entry_slot;

    if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
        CALL(Deck_BanishKind, player, kind, all, how);
        return;
    }

    /* the original reuses its first argument slot as a scratch pointer to the entry being looked at */
    entry_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
    player_offset = (player & 1) * sizeof(Player);

    index = 0;
    if ((GAME_VAR(uint16_t, ADDR(Player_HandCount) + player_offset) & 0xff00) != 0) {
        uint32_t deck = ADDR(Player_Deck) + player_offset;
        index = 0;
        *entry_slot = deck;
        for (;;) {
            uint32_t entry_addr = deck + index * 4;
            uint32_t id = GAME_VAR(uint16_t, entry_addr) & 0xfff;
            uint32_t card_id = CALL(Card_FromKind, kind);
            if (CALL(Card_SameName, id, card_id, kind) != 0) {
                uint32_t entry = GAME_VAR(uint32_t, entry_addr);
                if ((((entry >> 12) & 1) ^ player) == 0) {
                    if (all == 0 && sent != 0)
                        break;
                    sent++;
                    {
                        uint32_t again = GAME_VAR(uint32_t, entry_addr);
                        uint32_t side = player & 1;
                        uint32_t how_flag = (how != 0);
                        uint32_t serial = (uint8_t)(((uint8_t)((again >> 24) & 0x7f) << 1) + (uint8_t)((entry >> 12) & 1));
                        uint32_t from = (serial << 8) | side | (PLACE_DECK << 1);
                        uint32_t to = side | 0x11c;
                        uint32_t kind_low = kind & 0xffff;
                        CALL(Event_Post, EVENT_MOVE_CARD, from, to, how_flag);
                        if (kind_low == KIND_SWORD_OF_DEEP_SEATED || kind_low == KIND_WINGED_SAGE_FALCOS ||
                            kind_low == KIND_BEAST_OF_GILFER ||
                            (kind_low == KIND_WULF_LIGHTSWORN_BEAST && how != 0)) {
                            uint32_t recheck = GAME_VAR(uint32_t, entry_addr);
                            uint32_t queue_serial = ((recheck >> 12) & 1) + ((recheck >> 24) & 0x7f) * 2;
                            uint32_t queue_id = CALL(Card_FromKind, kind, queue_serial, 0);
                            uint32_t queued = (queue_id & 0xffff) | (player << 31) | 0x3a4e0000;
                            CALL(Effect_Queue, queued, queue_serial, 0);
                        }
                    }
                }
            }
            index++;
            *entry_slot = deck + index * 4;
            {
                uint32_t deck_count = GAME_VAR(uint16_t, ADDR(Player_HandCount) + player_offset);
                if (index >= (deck_count >> 8))
                    break;
            }
        }
    }

    index = 0;
    if ((GAME_VAR(uint16_t, ADDR(Player_GraveCount) + player_offset) & 0xff00) != 0) {
        uint32_t fusion = ADDR(Player_Fusion) + player_offset;
        index = 0;
        *entry_slot = fusion;
        for (;;) {
            uint32_t entry_addr = fusion + index * 4;
            uint32_t id = GAME_VAR(uint16_t, entry_addr) & 0xfff;
            uint32_t card_id = CALL(Card_FromKind, kind);
            if (CALL(Card_SameName, id, card_id, kind) != 0) {
                if (all == 0 && sent != 0)
                    break;
                sent++;
                {
                    uint32_t entry = GAME_VAR(uint32_t, entry_addr);
                    uint32_t side = player & 1;
                    uint32_t how_flag = (how != 0);
                    uint32_t serial = (uint8_t)(((uint8_t)((entry >> 24) & 0x7f) << 1) + (uint8_t)((entry >> 12) & 1));
                    uint32_t from = (serial << 8) | side | (PLACE_FUSION << 1);
                    uint32_t to = (how & 0xffff0000) | side | 0x11c;
                    uint32_t kind_low = kind & 0xffff;
                    CALL(Event_Post, EVENT_MOVE_CARD, from, to, how_flag);
                    if (kind_low == KIND_SWORD_OF_DEEP_SEATED || kind_low == KIND_WINGED_SAGE_FALCOS ||
                        kind_low == KIND_BEAST_OF_GILFER ||
                        (kind_low == KIND_WULF_LIGHTSWORN_BEAST && how != 0)) {
                        uint32_t recheck = GAME_VAR(uint32_t, entry_addr);
                        uint32_t queue_serial = ((recheck >> 12) & 1) + ((recheck >> 24) & 0x7f) * 2;
                        uint32_t queue_id = CALL(Card_FromKind, kind, queue_serial, 0);
                        uint32_t queued = (queue_id & 0xffff) | (player << 31) | 0x3a4e0000;
                        CALL(Effect_Queue, queued, queue_serial, 0);
                    }
                }
            }
            index++;
            *entry_slot = fusion + index * 4;
            {
                uint32_t fusion_count = GAME_VAR(uint16_t, ADDR(Player_GraveCount) + player_offset);
                if (index >= (fusion_count >> 8))
                    break;
            }
        }
    }

    CALL(Field_CountCoffinSeller, player, sent);
    {
        uint32_t turn_player = Duel_Phase & 1;
        CALL(Trigger_Post, turn_player, 0x1d, 0, player, sent);
    }
}
