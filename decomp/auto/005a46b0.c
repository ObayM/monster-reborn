#include "../decomp.h"

GAME_FN(0x5a46b0, CDECLCALL, uint32_t, EndPhase_FangOfCritias, (uint32_t param_1)) {
    uint32_t side = param_1 & 1;
    if ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00) > 0x400)
        return 1;
    do {
        uint32_t slot = (GAME_VAR(uint32_t, Duel_ListState) >> 8) & 0x7f;
        uint32_t base = side * 0xd44 + slot * 0x90;
        uint32_t id = GAME_VAR(uint32_t, Place_Card + base) & 0xfff;
        if (id != 0 && (GAME_VAR(uint8_t, Place_Flags + base) & 2) != 0) {
            uint16_t r = (uint16_t)CALL(Card_Kind, id);
            if (r == 0x267) {
                int32_t idx = (int32_t)CALL(Place_FindMark, param_1, slot, 0x267);
                if (idx >= 0) {
                    uint32_t b = GAME_VAR(uint8_t, Place_LinkValue + side * 0xd44 + slot * 0x90 + idx * 2);
                    if ((b & 1) == 0 && (int32_t)(GAME_VAR(uint32_t, Duel_Turn) & 0xffff) > (int32_t)(b >> 1)) {
                        uint32_t d = GAME_VAR(uint32_t, Place_Card + base);
                        uint32_t arg = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
                        if (CALL(Card_IsProhibited, id, arg) == 0) {
                            CALL(Event_ShowEffect, param_1, id, slot);
                        }
                        uint32_t card = CALL(Card_FromKind, 0x267);
                        uint32_t a1 = ((param_1 != 0) ? 0x8000u : 0u) | 0x4d;
                        uint32_t a2 = (((uint32_t)idx & 0xff) << 8) | (slot & 0xff);
                        CALL(Event_Post, a1, a2, card, 0x10b);
                        {
                            uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
                            uint32_t dx = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                            GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)dx;
                        }
                        return 0;
                    }
                }
            }
        }
        {
            uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
            uint32_t dx = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
            GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)dx;
        }
    } while ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00) <= 0x400);
    return 1;
}
