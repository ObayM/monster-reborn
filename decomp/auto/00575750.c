#include "../decomp.h"

/* triggers a tile transition event and update when the source cell type is set and destination is empty */
GAME_FN(0x575750, CDECLCALL, void, sub_575750, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t *tbl = (uint32_t *)Place_Card;
    uint32_t idx2 = ((param_2 >> 8) & 0xff) * 0x24 + (param_2 & 1) * 0x351;
    if ((tbl[idx2] & 0xfff) == 0) {
        return;
    }
    {
        uint32_t idx3 = ((param_3 >> 8) & 0xff) * 0x24 + (param_3 & 1) * 0x351;
        if ((tbl[idx3] & 0xfff) != 0) {
            return;
        }
    }
    {
        uint32_t arg = (param_2 & 0xff) != 0 ? 0x8083 : 0x83;
        CALL(Event_Post_5b9170, arg, param_2, param_3, 0);
        CALL(sub_575570, param_2, param_3);
    }
}
