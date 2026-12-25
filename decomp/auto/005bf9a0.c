#include "../decomp.h"

/* Records which dialog to show and its parameter, see enum dialog_kind */
GAME_FN(0x5bf9a0, CDECLCALL, void, Dialog_SetKind, (uint32_t kind, uint32_t param)) {
    Dialog_Kind = kind;
    Dialog_Param = param;
}
