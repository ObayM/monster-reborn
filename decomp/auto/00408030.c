#include "../decomp.h"

/* Advances the card-selection state machine for the currently highlighted slot. */
GAME_FN(0x408030, CDECLCALL, void, Command_ActivateOnField, (void)) {
    uint32_t raw = Event_Current;
    uint32_t side = ((raw & 0xffffu) >> 15) & 1u;
    uint32_t row = Event_Arg1;
    uint8_t *entry = (uint8_t *)(ADDR(Place_Card) + row * 0x90u + side * 0xd44u);

    uint32_t stateReg = Command_State;
    uint32_t card = FIELD(uint32_t, entry, 0) & 0xfffu;

    if (card == 0u) {
        Command_State = stateReg & 0xffffbfffu;
        return;
    }

    uint32_t state = stateReg & 0x7fu;
    if (state > 3u) {
        return;
    }

    if (state == 0u) {
        uint32_t id = CALL(Card_Kind, card) & 0xffffu;
        CALL(Reaction_OnCardActivated, side, id);

        uint32_t x = Command_State;
        Command_State = x ^ (((x + 1u) ^ x) & 0x7fu);
        return;
    }

    if (state == 1u) {
        uint8_t *base = (uint8_t *)(uint32_t)DuelField_Instance;
        uint32_t cur = FIELD(uint32_t, base, 0x132c);
        uint8_t *endp = base + 0x1330;

        if (cur != FIELD(uint32_t, endp, 0)) {
            do {
                uint8_t *node = (uint8_t *)cur;
                uint32_t obj = FIELD(uint32_t, node, 4);
                uint32_t vtbl = FIELD(uint32_t, (uint8_t *)obj, 0);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)vtbl, 4);

                if ((CALL_THIS(fn, obj) & 0xffu) != 0u) {
                    return;
                }
                cur += 0x10u;
            } while (cur != FIELD(uint32_t, endp, 0));
        }

        uint8_t flags = FIELD(uint8_t, entry, 6);
        if ((flags & 0x02u) == 0u) {
            uint32_t bit0 = flags & 1u;
            uint32_t bit1 = (flags >> 1) & 1u;
            uint32_t rowLow = row & 0xffu;
            uint32_t arg = (side & 0xffu) | (rowLow << 8) |
                           (bit0 << 16) | ((1u - bit1) << 24);

            CALL_THIS(AT_CardAnim_Start, rowLow << 8, 2u, arg);
        }

        uint32_t x = Command_State;
        Command_State = x ^ (((x + 1u) ^ x) & 0x7fu);
        return;
    }

    if (state == 2u) {
        FIELD(uint8_t, entry, 6) |= 0x02u;

        uint16_t counter = Place_NextStamp;
        FIELD(uint16_t, entry, 4) = counter;
        Place_NextStamp = (uint16_t)(counter + 1u);

        CALL(Place_SetFlag, side, row, 1u, 1u);

        uint32_t id = CALL(Card_Kind, card) & 0xffffu;
        CALL(Reaction_OnCardPlayed, side, id);

        uint32_t x = Command_State;
        Command_State = x ^ (((x + 1u) ^ x) & 0x7fu);
        return;
    }

    {
        uint8_t *base = (uint8_t *)(uint32_t)DuelField_Instance;
        uint32_t cur = FIELD(uint32_t, base, 0x132c);
        uint8_t *endp = base + 0x1330;

        if (cur != FIELD(uint32_t, endp, 0)) {
            do {
                uint8_t *node = (uint8_t *)cur;
                uint32_t obj = FIELD(uint32_t, node, 4);
                uint32_t vtbl = FIELD(uint32_t, (uint8_t *)obj, 0);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)vtbl, 4);

                if ((CALL_THIS(fn, obj) & 0xffu) != 0u) {
                    return;
                }
                cur += 0x10u;
            } while (cur != FIELD(uint32_t, endp, 0));
        }

        uint32_t x = Command_State;
        Command_State = x & 0xffffbfffu;
    }
}
