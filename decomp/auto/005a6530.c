#include "../decomp.h"

/* checks whether card 0x5a6 is on the field for the player; for each matching slot where Card_IsProhibited returns 0, runs the follow-up calls */
GAME_FN(0x5a6530, CDECLCALL, uint32_t, sub_5a6530, (uint32_t player)) {
    if (CALL(Grave_CountKind, player, 0x5a6) == 0) {
        return 1;
    }
    uint32_t side = player & 1;
    uint32_t off = side * 0xd44;
    if ((uint16_t)GAME_VAR(uint8_t, Player_GraveCount + off) == 0) {
        return 1;
    }
    uint32_t *p = (uint32_t *)(Player_Grave + off);
    int32_t i = 0;
    do {
        uint32_t id = CALL(Card_Kind, (uint32_t)(*(uint16_t *)p & 0xfff));
        if ((int16_t)id == 0x5a6) {
            uint32_t v = *p;
            uint32_t r = CALL(Card_IsProhibited, v & 0xfff, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2);
            if (r == 0) {
                uint32_t w = *p;
                uint32_t g = CALL(Card_FromKind, 0x5a6);
                CALL(Event_PostCardEvent, player, 0xe, g, ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2);
                CALL(sub_5787f0, player, 200);
            }
        }
        i++;
        p++;
    } while (i < (int32_t)GAME_VAR(uint8_t, Player_GraveCount + off));
    return 1;
}
