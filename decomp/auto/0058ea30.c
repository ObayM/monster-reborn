#include "../decomp.h"

/* queries a per-object bit against a global state byte, invoking a state-change callback when the mode table entry is set */
GAME_FN(0x58ea30, CDECLCALL, uint16_t, sub_58ea30, (uint8_t *param)) {
    uint32_t u, idx;

    if (FIELD(uint8_t, param, 4) & 4)
        return 0;

    uint32_t state = GAME_VAR(uint8_t, Ask_RunStep);

    if (state == 0x7f) {
        u = FIELD(uint8_t, param, 2) & 1;
        idx = (0u - 1u - u) & 1; /* 1 - u */
        if (FIELD(uint8_t, (void *)Player_HandCount, idx * 0xd44) != 0)
            CALL(Question_Discard, 1 - u, 1, 0, 1);
        return 0x7e;
    }

    if (state == 0x80) {
        u = FIELD(uint8_t, param, 2) & 1;
        if (FIELD(uint8_t, (void *)Player_HandCount, u * 0xd44) != 0)
            CALL(Question_Discard, u, 1, 0, 0);
        return 0x7f;
    }

    return 0;
}
