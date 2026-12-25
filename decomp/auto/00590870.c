#include "../decomp.h"

/* mode-dependent selection handler: returns a status code in AX, updating selection state */
GAME_FN(0x590870, CDECLCALL, uint16_t, sub_590870, (uint8_t *param))
{
    uint8_t mode;
    uint32_t sel;
    uint32_t r;

    if (FIELD(uint8_t, param, 4) & 4)
        return 0;

    mode = GAME_VAR(uint8_t, Ask_RunStep);
    if (mode == 0x7e) {
        uint32_t slot = ((uint32_t)GAME_VAR(uint16_t, Question_Result2) << 16) |
                        (uint32_t)GAME_VAR(uint16_t, Question_Result);
        uint8_t *p = (uint8_t *)guest_frame() + 8;
        sel = 1u - (uint32_t)(FIELD(uint8_t, param, 2) & 1);
        *(uint32_t *)p = slot;
        r = CALL(Summon_SpecialAsk, sel, p, 1, 0x20, 0xe, sel);
        return (r & 0xFFFF0000u) | 0x7du;
    }
    if (mode == 0x7f) {
        if (GAME_VAR(uint16_t, Question_Result) == 0)
            return 0;
        sel = 1u - (uint32_t)(FIELD(uint8_t, param, 2) & 1);
        r = CALL(Question_SummonFromGrave, sel, (uint32_t)FIELD(uint16_t, param, 0), 0);
        return (r & 0xFFFF0000u) | 0x7eu;
    }
    if (mode == 0x80) {
        sel = 1u - (uint32_t)(FIELD(uint8_t, param, 2) & 1);
        if (CALL(Selection_Build, sel, 0x5f0, 0) == 0)
            return 0;
        if (CALL(Field_CountFreeZones, sel) == 0)
            return 0;
        if (CALL(Player_CanSpecialSummon, sel) == 0)
            return 0;
        r = CALL(Question_YesNo, sel, 0x5f0);
        return (r & 0xFFFF0000u) | 0x7fu;
    }
    return ((uint32_t)mode - 0x80u) & 0xFFFF0000u;
}
