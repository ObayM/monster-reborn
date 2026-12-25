#include "../decomp.h"

/* builds a temporary 12-byte object from param2 and passes it with param1 to another helper */
GAME_FN(0x5cd338, CDECLCALL, uint32_t, sub_5cd338, (uint32_t param1, uint32_t param2)) {
    uint32_t local[3];
    CALL(ParseFloat12_5cea18, (uint32_t)local, (uint32_t)&param2, param2, 0, 0, 0, 0);
    return CALL(sub_5cd2f5, (uint32_t)local, param1);
}
