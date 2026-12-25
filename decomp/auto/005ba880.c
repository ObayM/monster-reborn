#include "../decomp.h"

GAME_FN(0x5ba880, CDECLCALL, void, Chain_SendAnswer, (uint16_t *p, uint32_t a2, uint32_t a3)) {
    uint32_t flags = GAME_VAR(uint32_t, Trigger_State);
    if ((flags & 0x7f00) == 0) {
        if (CALL(Effect_CanActivate, p, a2, a3) == 0)
            return;
    } else {
        int i = 0;
        if (((flags >> 8) & 0x7f) == 0)
            return;
        for (;;) {
            uint8_t b = *((const uint8_t *)&GAME_VAR(uint32_t, Trigger_State) + 2 + i);
            uint16_t w = p[1]; /* offset 0x02 */
            p[1] = (uint16_t)(((uint32_t)(b & 0x3f) << 6) | (w & 0xf03f));
            const uint8_t *tbl = (const uint8_t *)Trigger_Places + i * 4;
            p[8] = *(const uint16_t *)tbl;        /* offset 0x10 */
            p[9] = *(const uint16_t *)(tbl + 2);  /* offset 0x12 */
            if (CALL(Effect_CanActivate, p, a2, a3) != 0)
                break;
            i++;
            if (!(i < (int)((GAME_VAR(uint32_t, Trigger_State) >> 8) & 0x7f)))
                return;
        }
    }
    if (GAME_VAR(uint8_t, Chain_AskStep) & 0x80)
        CALL(Net_Send, 0xf056, p, 0x14);
    else
        CALL(Net_Send, 0xf053, p, 0x14);
}
