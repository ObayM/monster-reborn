#include "../decomp.h"

GAME_FN(0x449780, CDECLCALL, uint32_t, FieldView_MarkZone, (uint32_t a, uint32_t b)) {
    return CALL(FieldView_SetMarkedZone, (uint32_t)FieldView_Instance, a, b);
}
