#include "../decomp.h"

GAME_FN(0x449780, CDECLCALL, uint32_t, FieldView_MarkZone, (uint32_t player, uint32_t zone)) {
    return CALL(FieldView_SetMarkedZone, FieldView_Instance, player, zone);
}
