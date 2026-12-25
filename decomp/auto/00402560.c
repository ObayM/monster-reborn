#include "../decomp.h"

/* the text of dialog string idx: an offset from the second table points into the first */
GAME_FN(0x402560, CDECLCALL, int32_t, Dialog_Text, (int32_t idx)) {
    uint32_t strings = CALL(GameFile_GetData, 0x5f24e8);
    uint32_t offsets = CALL(GameFile_GetData, 0x5f24b8);
    return (int32_t)(offsets + FIELD(uint32_t, strings, idx * 4));
}
