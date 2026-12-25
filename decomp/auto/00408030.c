#include "../types/duel.h"

/* Activates the card in the picked field slot, one step of the command per run. */
GAME_FN(0x408030, CDECLCALL, void, Command_ActivateOnField, (void)) {
    /* the player is the top bit of the current event's number */
    uint32_t command = Event_Current;
    uint32_t player = ((command & 0xffffu) >> 15) & 1u;
    uint32_t slot = Event_Arg1;
    Place *entry = (Place *)(ADDR(Place_Card) + slot * 0x90u + player * 0xd44u);

    uint32_t saved_state = Command_State;
    uint32_t id = entry->card.id;

    if (id == 0u) {
        Command_State = saved_state & 0xffffbfffu;
        return;
    }

    uint32_t step = saved_state & 0x7fu;
    if (step > 3u) {
        return;
    }

    if (step == 0u) {
        uint32_t kind = CALL(Card_Kind, id) & 0xffffu;
        CALL(Reaction_OnCardActivated, player, kind);

        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1u) ^ state) & 0x7fu);
        return;
    }

    if (step == 1u) {
        /* every listener on the duel field may hold the command back for a while */
        uint8_t *field = (uint8_t *)(uint32_t)DuelField_Instance;
        uint32_t current = FIELD(uint32_t, field, 0x132c);
        uint8_t *list_end = field + 0x1330;

        if (current != FIELD(uint32_t, list_end, 0)) {
            do {
                uint8_t *node = (uint8_t *)current;
                uint32_t listener = FIELD(uint32_t, node, 4);
                uint32_t vtbl = FIELD(uint32_t, (uint8_t *)listener, 0);
                uint32_t method = FIELD(uint32_t, (uint8_t *)vtbl, 4);

                if ((CALL_THIS(method, listener) & 0xffu) != 0u) {
                    return;
                }
                current += 0x10u;
            } while (current != FIELD(uint32_t, list_end, 0));
        }

        /* a set card is turned over: show the flip unless it was already face up */
        uint8_t flags = FIELD(uint8_t, entry, 6);
        if ((flags & 0x02u) == 0u) {
            uint32_t defense = flags & 1u;
            uint32_t face_up = (flags >> 1) & 1u;
            uint32_t slot_low = slot & 0xffu;
            uint32_t anim = (player & 0xffu) | (slot_low << 8) | (defense << 16) | ((1u - face_up) << 24);

            CALL_THIS(AT_CardAnim_Start, slot_low << 8, 2u, anim);
        }

        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1u) ^ state) & 0x7fu);
        return;
    }

    if (step == 2u) {
        FIELD(uint8_t, entry, 6) |= 0x02u;

        uint16_t stamp = Place_NextStamp;
        entry->stamp = stamp;
        Place_NextStamp = (uint16_t)(stamp + 1u);

        CALL(Place_SetFlag, player, slot, PLACE_FLAG_IN_USE, 1);
        uint32_t kind = CALL(Card_Kind, id) & 0xffffu;
        CALL(Reaction_OnCardPlayed, player, kind);

        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1u) ^ state) & 0x7fu);
        return;
    }

    {
        uint8_t *field = (uint8_t *)(uint32_t)DuelField_Instance;
        uint32_t current = FIELD(uint32_t, field, 0x132c);
        uint8_t *list_end = field + 0x1330;

        if (current != FIELD(uint32_t, list_end, 0)) {
            do {
                uint8_t *node = (uint8_t *)current;
                uint32_t listener = FIELD(uint32_t, node, 4);
                uint32_t vtbl = FIELD(uint32_t, (uint8_t *)listener, 0);
                uint32_t method = FIELD(uint32_t, (uint8_t *)vtbl, 4);

                if ((CALL_THIS(method, listener) & 0xffu) != 0u) {
                    return;
                }
                current += 0x10u;
            } while (current != FIELD(uint32_t, list_end, 0));
        }

        uint32_t state = Command_State;
        Command_State = state & 0xffffbfffu;
    }
}
