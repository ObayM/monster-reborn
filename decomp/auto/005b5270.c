#include "../decomp.h"

GAME_FN(0x5b5270, CDECLCALL, uint32_t, Cpu_WantsMysticBox, (void *obj)) {
    uint32_t side = FIELD(uint8_t, obj, 2) & 1;
    int32_t count = (int32_t)CALL(Field_CountMonsters, side);
    return (count > 1) ? 1 : 0;
}
