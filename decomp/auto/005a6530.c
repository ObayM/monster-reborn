#include "../decomp.h"

GAME_FN(0x5a6530, CDECLCALL, uint32_t, Standby_MarieTheFallenOne, (uint32_t player)) {
    if (CALL(Grave_CountKind, player, 0x5a6) == 0) {
        return 1;
    }
    uint32_t side = player & 1;
    uint32_t off = side * 0xd44;
    if ((uint16_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + off) == 0) {
        return 1;
    }
    uint32_t *p = (uint32_t *)(ADDR(Player_Grave) + off);
    int32_t i = 0;
    do {
        uint32_t id = CALL(Card_Kind, (uint32_t)(*(uint16_t *)p & 0xfff));
        if ((int16_t)id == 0x5a6) {
            uint32_t v = *p;
            uint32_t r = CALL(Card_IsProhibited, v & 0xfff, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2);
            if (r == 0) {
                uint32_t w = *p;
                uint32_t g = CALL(Card_FromKind, 0x5a6);
                CALL(Event_ShowEffectAt, player, 0xe, g, ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2);
                CALL(Player_GainLife, player, 200);
            }
        }
        i++;
        p++;
    } while (i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_GraveCount) + off));
    return 1;
}
