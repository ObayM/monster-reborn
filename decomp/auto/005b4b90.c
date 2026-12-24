#include "../decomp.h"

typedef struct DuelEvalOut3_5b4b90 {
    int32_t f0; /* 0x00 */
    int32_t f1; /* 0x04 */
    int32_t f2; /* 0x08 */
} DuelEvalOut3_5b4b90;
_Static_assert(offsetof(DuelEvalOut3_5b4b90, f0) == 0x00 &&
               offsetof(DuelEvalOut3_5b4b90, f1) == 0x04 &&
               offsetof(DuelEvalOut3_5b4b90, f2) == 0x08,
               "DuelEvalOut3_5b4b90");

/* Returns 1 when the coordinate from sub_5aff10 lies inside an active evaluated card range. */
GAME_FN(0x5b4b90, CDECLCALL, int32_t, Duel_CheckRange_5b4b90, (uint8_t *obj)) {
    int32_t coord = (int32_t)(uintptr_t)obj;
    int32_t outB = 0;
    DuelEvalOut3_5b4b90 eval = {0, 0, 0};

    CALL_CDECL(0x5aff10, (uint32_t)(obj[2] & 1u),
               (uint32_t)(uintptr_t)&coord,
               (uint32_t)(uintptr_t)&outB, 1u);

    uint32_t u = (uint32_t)(obj[2] & 1u);
    int32_t idx = 0;
    int32_t off = 0;

    do {
        uint32_t bank = (0xffffffffu - u) & 1u;
        bank *= 0xd44u;

        uint8_t *row = (uint8_t *)(uintptr_t)(0xa55d74u + bank + (uint32_t)off);
        if ((FIELD(uint32_t, row, 0) & 0xfffu) != 0u) {
            bank = (0xffffffffu - u) & 1u;
            bank *= 0xd44u;
            row = (uint8_t *)(uintptr_t)(0xa55d74u + bank + (uint32_t)off);

            if ((FIELD(uint8_t, row, 6) & 2u) != 0u) {
                uint32_t player = 1u - u;
                CALL_CDECL(0x56dd30, player, (uint32_t)idx,
                           (uint32_t)(uintptr_t)&eval);

                u = (uint32_t)(obj[2] & 1u);
                bank = (0xffffffffu - u) & 1u;
                bank *= 0xd44u;
                row = (uint8_t *)(uintptr_t)(0xa55d74u + bank + (uint32_t)off);

                if ((FIELD(uint8_t, row, 6) & 1u) != 0u) {
                    if (eval.f2 > coord) {
                        if (eval.f1 < coord) {
                            return 1;
                        }
                    }
                } else {
                    if (eval.f1 > coord) {
                        if (eval.f2 < coord) {
                            return 1;
                        }
                    }
                }
            }
        }

        off += 0x90;
        idx++;
    } while (off <= 0x240);

    return 0;
}
