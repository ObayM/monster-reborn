#include "../decomp.h"

/* Checks a card action and posts the corresponding card selection/event sequence */
typedef struct CardAction CardAction;
struct CardAction {
    uint16_t cardId; /* 0x00 */
    uint16_t flags;  /* 0x02 */
    uint8_t mode;    /* 0x04 */
};
_Static_assert(offsetof(CardAction, cardId) == 0 &&
               offsetof(CardAction, flags) == 2 &&
               offsetof(CardAction, mode) == 4, "CardAction");

GAME_FN(0x58f640, CDECLCALL, uint16_t, sub_58f640, (CardAction *action)) {
    uint8_t buffer[256];

    if ((action->mode & 4) != 0) {
        return 0;
    }

    if (GAME_VAR(uint8_t, 0xa55c8a) != 0x80) {
        if (GAME_VAR(uint16_t, 0xa558b4) != 0) {
            uint32_t id = CALL(Card_GetId, (uint32_t)action->cardId);
            uint32_t selected = CALL(Selection_Build,
                                           (uint32_t)(action->flags & 1),
                                           id, 0);
            if (selected != 0) {
                uint32_t b = (uint32_t)(action->flags & 1);
                CALL(Event_Post_5b9170, (b << 15) | 0x60u, 1u, 0u, 0u);

                uint32_t g = GAME_VAR(uint32_t, 0xa582a4);
                uint32_t p3 = ((g >> 12) & 1u) + ((g >> 24) & 0x7fu) * 2u;
                b = (uint32_t)(action->flags & 1);
                CALL(Event_Post_5b9170, (b << 15) | 0x6cu, 0xdu, p3, 0u);

                b = (uint32_t)(action->flags & 1);
                CALL(Event_Post_5b9170, (b << 15) | 0x20u, 0x2fau, 0xdu, 0u);

                b = (uint32_t)(action->flags & 1);
                CALL(Event_Post_5b9170, (b << 15) | 0xf1u, 0xfu, 0u, 0u);

                b = (uint32_t)(action->flags & 1);
                CALL(Event_Post_5b9170, (b << 15) | 0x20u, 0x2fau, 0xdu, 0u);
            }
        }
        return 0;
    }

    {
        uint32_t id = CALL(Card_GetId, (uint32_t)action->cardId);
        uint32_t selected = CALL(Selection_Build,
                                       (uint32_t)(action->flags & 1),
                                       id, 0);
        if (selected == 0) {
            return 0;
        }

        uint8_t g = GAME_VAR(uint8_t, Duel_Seats);
        uint32_t bit = (uint32_t)(action->flags & 1);
        uint32_t v = (((uint32_t)g >> 1) & 3u) >> bit;
        if ((v & 1u) != 0) {
            GAME_VAR(uint16_t, 0xa558b4) = 1;
            return 0x7f;
        }

        {
            uint32_t cardId = CALL(Card_GetIntID, 0x2fau);
            uint32_t strId = CALL(sub_402290, cardId);
            CALL(Format_ExpandString, buffer, 0x47u, strId);
            CALL(sub_5bf800, buffer);
            CALL(SetGlobalPair_5bf9a0, 1u, 0u);
        }
        return 0x7f;
    }
}
