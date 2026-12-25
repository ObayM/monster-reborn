#include "../decomp.h"

typedef struct Msg_58dec0 {
    uint16_t id;     /* 0x00 */
    uint8_t flags;   /* 0x02 */
    uint8_t pad03;   /* 0x03 */
    uint8_t field4;  /* 0x04 */
} Msg_58dec0;
_Static_assert(offsetof(Msg_58dec0, id) == 0 &&
               offsetof(Msg_58dec0, flags) == 2 &&
               offsetof(Msg_58dec0, field4) == 4, "Msg_58dec0");

/* processes a small message and returns one of several command codes */
GAME_FN(0x58dec0, CDECLCALL, uint16_t, sub_58dec0, (Msg_58dec0 *msg)) {
    uint32_t mode;
    uint32_t side;
    uint32_t card;
    uint32_t result;

    if ((msg->field4 & 4u) == 0) {
        mode = (uint32_t)GAME_VAR(uint8_t, 0x00a55c8a);

        if (mode == 0x7e) {
            uint32_t ev = (((uint32_t)(msg->flags & 1u)) << 15) | 0x60u;
            CALL(Event_Post_5b9170, ev, 0u, 0u, 0u);
            return 0x7du;
        }

        if (mode == 0x7f) {
            side = msg->flags & 1u;
            CALL(sub_5adb10, side, 0x00a582a4u, 1u, 0u, 0x0du, side);
            return 0x7eu;
        }

        if (mode == 0x80) {
            side = msg->flags & 1u;
            if (CALL(Player_CanSpecialSummon, side) == 0) {
                return 0;
            }

            side = msg->flags & 1u;
            if (CALL(Field_CountFreeZones, side) == 0) {
                return 0;
            }

            side = msg->flags & 1u;
            if (FIELD(uint32_t, (uint8_t *)&GAME_VAR(uint8_t, Player_State), side * 0xd44u) & 0x10000u) {
                return 0;
            }

            card = CALL(Card_Kind, (uint32_t)msg->id);
            side = msg->flags & 1u;
            result = CALL(Selection_Build, side, card, 0u);
            return result ? 0x7fu : 0u;
        }
    }

    side = msg->flags & 1u;
    CALL(Player_SetFlagBit_579930, side, 0x14u, 1u);
    side = msg->flags & 1u;
    CALL(Player_SetFlagBit_579930, side, 0x15u, 1u);
    return 0;
}
